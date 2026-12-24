using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text.RegularExpressions;

// Never prune V37, general telemetry, incomplete sessions or grade data.
// Only closed school recordings carry both the version and instructor markers.
internal sealed class RecordingHistory {
    internal const long Budget = 64L * 1024 * 1024;
    internal FileInfo File;
    internal int Score;
    internal string Skill;

    static RecordingHistory Inspect(FileInfo file) {
        if ((file.Attributes & FileAttributes.ReparsePoint)!=0 ||
            !Regex.IsMatch(file.Name,@"^coach-session-\d+-\d+\.csv$")) return null;
        using(var stream=file.Open(FileMode.Open,FileAccess.Read,FileShare.Read)) {
            string header;
            using(var first=new StreamReader(stream,System.Text.Encoding.UTF8,true,1024,true))
                header=first.ReadLine();
            if(header==null || !header.StartsWith("# "+School.BuildVersion+" school-skidpad;"))return null;
            stream.Seek(Math.Max(0,stream.Length-8192),SeekOrigin.Begin);
            using(var reader=new StreamReader(stream)) {
                string tail=reader.ReadToEnd().TrimEnd();
                var last=tail.Substring(tail.LastIndexOf('\n')+1);
                var skill=Regex.Match(last,@"^# instructor  (Donut|Figure 8|Full Corner|Manji|Practice) \|");
                if(!skill.Success)return null;
                var grades=Regex.Matches(tail,@"(?m)^# at_s=[^\n]*? (10|[0-9])/10\b");
                if(grades.Count==0 && skill.Groups[1].Value!="Practice")return null;
                return new RecordingHistory{File=file,Skill=skill.Groups[1].Value,
                    Score=grades.Count==0?-1:int.Parse(grades[grades.Count-1].Groups[1].Value)};
            }
        }
    }

    // Rank within each exercise before selecting any candidates for removal.
    // The protected sets can overlap. Their union may exceed the soft budget.
    // Only session files are eligible. The score XML owns every achievement.
    internal static IEnumerable<RecordingHistory> Expired(IEnumerable<RecordingHistory> all,long limit) {
        foreach(var group in all.GroupBy(r=>r.Skill)) {
            long bytes=group.Sum(r=>r.File.Length);
            if(bytes<=limit)continue;
            var keep=new HashSet<RecordingHistory>(group.OrderByDescending(r=>r.Score)
                .ThenByDescending(r=>r.File.LastWriteTimeUtc).Take(10));
            foreach(var file in group.OrderByDescending(r=>r.File.LastWriteTimeUtc).Take(3))keep.Add(file);
            foreach(var item in group.OrderBy(r=>r.File.LastWriteTimeUtc)) {
                if(bytes<=limit)break;
                if(keep.Contains(item))continue;
                bytes-=item.File.Length;
                yield return item;
            }
        }
    }

    internal static void Maintain(string folder) {
        try {
            var dir=new DirectoryInfo(folder);
            if(!dir.Exists || (dir.Attributes & FileAttributes.ReparsePoint)!=0)return;
            var files=dir.GetFiles("coach-session-*.csv");
            if(files.Sum(f=>f.Length)<=Budget)return;
            var recordings=files.Select(Inspect).Where(r=>r!=null).ToList();
            foreach(var item in Expired(recordings,Budget)) {
                var f=item.File;
                long bytes=f.Length;
                DateTime written=f.LastWriteTimeUtc;
                f.Refresh();
                if(f.Exists && f.Length==bytes && f.LastWriteTimeUtc==written && Inspect(f)!=null)f.Delete();
            }
        } catch(IOException) { /* Busy or unavailable. Retry next launch. */ }
          catch(UnauthorizedAccessException) { /* Read-only installations remain usable. */ }
    }

    internal static void Check(string temp) {
        Directory.CreateDirectory(temp);
        var data=new List<RecordingHistory>();
        for(int i=0;i<22;i++){
            string path=Path.Combine(temp,"coach-session-1000-"+i+".csv");
            string skill=i<20?"Donut":"Figure 8";
            System.IO.File.WriteAllText(path,"# "+School.BuildVersion+" school-skidpad; test\n# at_s=1.0 test "+(i<10?10:3)+"/10\n# instructor  "+skill+" | test\n");
            System.IO.File.SetLastWriteTimeUtc(path,DateTime.UtcNow.AddMinutes(i-30));
            data.Add(Inspect(new FileInfo(path)));
        }
        var expired=Expired(data,1).ToArray();
        if(expired.Length!=7 || expired.Any(r=>r.Score==10 || r.Skill!="Donut") ||
           Expired(data,Budget).Any())throw new InvalidDataException("Retention failed");
    }
}
