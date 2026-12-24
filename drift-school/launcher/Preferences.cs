using System;
using System.IO;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;
using System.Linq;
using System.Collections.Generic;
using System.Xml.Linq;
using System.Xml;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Globalization;

partial class School {
    static XDocument LoadDoc(string f){
        if (draft.ContainsKey(f)) return new XDocument(draft[f]);
        string p=config(f);if(!File.Exists(p))p=Path.Combine(data,"config",f);
        if(!File.Exists(p)&&f=="school-controls.xml")return new XDocument(new XElement("params",new XAttribute("name","Drift School controls")));
        using(var reader=XmlReader.Create(p,new XmlReaderSettings{XmlResolver=null,DtdProcessing=DtdProcessing.Parse,MaxCharactersFromEntities=10000}))
            return XDocument.Load(reader);
    }
    static void SaveDoc(string f,XDocument doc){
        if (staging) { draft[f]=new XDocument(doc); return; }
        if(Process.GetProcessesByName("speed-dreams-2").Length!=0)throw new IOException("Close the game before saving settings.");
        Directory.CreateDirectory(cfg);string file=config(f),tmp=file+"."+Guid.NewGuid()+".tmp";
        if(doc.DocumentType!=null)doc.DocumentType.ReplaceWith(new XDocumentType("params",null,"params.dtd",null));
        using(var w=XmlWriter.Create(tmp,new XmlWriterSettings{Indent=true,Encoding=new System.Text.UTF8Encoding(false)}))doc.Save(w);
        if(File.Exists(file))File.Replace(tmp,file,file+".last-backup");else File.Move(tmp,file);
    }
    static XElement Child(XElement parent,string kind,string name){
        var e=parent.Elements(kind).FirstOrDefault(t=>(string)t.Attribute("name")==name);
        if(e==null){e=new XElement(kind,new XAttribute("name",name));parent.Add(e);}return e;
    }
    static XElement Section(XDocument doc,string path){
        var e=doc.Root;foreach(var part in path.Split('/'))e=Child(e,"section",part);return e;
    }
    static void Set(XDocument d,string path,string key,object val){
        Child(Section(d,path),val is string?"attstr":"attnum",key).SetAttributeValue("val",val);
    }
    static string Get(XDocument d,string path,string key,string fallback){
        var e=Section(d,path).Elements().FirstOrDefault(x=>(string)x.Attribute("name")==key);
        return e==null?fallback:(string)e.Attribute("val")??fallback;
    }
}
