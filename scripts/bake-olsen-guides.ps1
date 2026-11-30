param([Parameter(Mandatory)][string]$Mesh,[Parameter(Mandatory)][string]$Course,[Parameter(Mandatory)][string]$Ink)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$data=Get-Content -LiteralPath $Course -Raw|ConvertFrom-Json
$bin=[Convert]::FromBase64String((Get-Content -LiteralPath $Ink -Raw).Trim())
$mem=[IO.MemoryStream]::new($bin)
$zip=[IO.Compression.GZipStream]::new($mem,[IO.Compression.CompressionMode]::Decompress)
$reader=[IO.StreamReader]::new($zip)
$marks=$reader.ReadToEnd()|ConvertFrom-Json
$reader.Dispose()
$mask=[Drawing.Bitmap]::new(3480,2540)
$g=[Drawing.Graphics]::FromImage($mask)
$colors=@('#FFE64F','#4082FF','#FF59A7')
for($i=0;$i -lt $marks.Count;$i++){
 $brush=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($colors[$i]))
 foreach($item in $marks[$i].ink){$g.FillRectangle($brush,[int]($item[0]-1),[int]($item[1]-1),[int]($item[2]+2),3)}
 $brush.Dispose()
}
$g.Dispose()
$xx=@($data.rows.left.x)+@($data.rows.right.x)|Measure-Object -Minimum -Maximum
$yy=@($data.rows.left.y)+@($data.rows.right.y)|Measure-Object -Minimum -Maximum
$scale=[Math]::Min(1900/($xx.Maximum-$xx.Minimum),1295/($yy.Maximum-$yy.Minimum))
$ox=1000-($xx.Minimum+$xx.Maximum)/2*$scale
$oy=747.5+($yy.Minimum+$yy.Maximum)/2*$scale
$dir=Split-Path -Parent $Mesh
$tex=[Drawing.Bitmap]::new((Join-Path $dir 'road1.png'))
$src=[IO.File]::ReadAllText((Resolve-Path -LiteralPath $Mesh).Path)
$pattern='(?ms)(name "TKMN(\d+)"\r?\n)texture "road1\.png" base(\r?\n.*?numvert (\d+)\r?\n)(.*?)(numsurf 1\r?\nSURF [^\r\n]+\r?\nmat \d+\r?\nrefs \d+\r?\n)(.*?)(?=kids 0)'
$count=0
$src=[regex]::Replace($src,$pattern,{
 param($m)
 $verts=@($m.Groups[5].Value.Trim().Split([char]10) | ForEach-Object { ,([double[]](($_.Trim() -split '\s+') | Select-Object -First 3)) })
 $refs=@($m.Groups[7].Value.Trim().Split([char]10)| ForEach-Object { ,($_.Trim() -split '\s+') })
 if($verts.Count -ne $refs.Count -or $verts.Count%2){throw 'Unexpected road strip layout'}
 $byIndex=@{};foreach($r in $refs){$byIndex[[int]$r[0]]=$r}
 $rows=@(for($i=0;$i -lt $verts.Count;$i+=2){
     $a=$verts[$i];$b=$verts[$i+1];$ra=$byIndex[$i];$rb=$byIndex[$i+1]
     if([double]$ra[1] -ne [double]$rb[1]){throw 'Unexpected base UV pairing'}
     [pscustomobject]@{u=[double]$ra[1];a=$a;b=$b;va=[double]$ra[2];vb=[double]$rb[2]}
 })|Sort-Object u
 $lo=$rows[0].u;$hi=$rows[-1].u
 if($hi -le $lo){throw 'Degenerate strip UV'}
 $bitmap=[Drawing.Bitmap]::new(512,128,[Drawing.Imaging.PixelFormat]::Format24bppRgb)
 $seg=0;$painted=$false
 for($x=0;$x -lt 512;$x++){
   $u=$lo+($hi-$lo)*($x+.5)/512
   while($seg -lt $rows.Count-2 -and $u -gt $rows[$seg+1].u){$seg++}
   $a=$rows[$seg];$b=$rows[$seg+1];$t=($u-$a.u)/($b.u-$a.u)
   $x1=$a.a[0]+$t*($b.a[0]-$a.a[0]);$y1=-($a.a[2]+$t*($b.a[2]-$a.a[2]))
   $x2=$a.b[0]+$t*($b.b[0]-$a.b[0]);$y2=-($a.b[2]+$t*($b.b[2]-$a.b[2]))
   $tx=[int][math]::Floor(($u-[math]::Floor($u))*$tex.Width)
   for($y=0;$y -lt 128;$y++){
     $v=1-($y+.5)/128
     $f=($v-$a.va)/($a.vb-$a.va)
     $px=[int][math]::Floor(($ox+($x1+$f*($x2-$x1))*$scale)*3481/2000)
     $py=[int][math]::Floor(7+($oy-($y1+$f*($y2-$y1))*$scale)*2525/1450)
     $ty=[int][math]::Floor(($y+.5)/128*$tex.Height)
     $base=$tex.GetPixel($tx,$ty)
     if($px -ge 0 -and $px -lt $mask.Width -and $py -ge 0 -and $py -lt $mask.Height){
       $c=$mask.GetPixel($px,$py)
       if($c.A -gt 0){$base=$c;$painted=$true}
     }
     $bitmap.SetPixel($x,$y,$base)
   }
 }
 if(!$painted){$bitmap.Dispose();return $m.Value}
 $name='school-road-'+$m.Groups[2].Value+'.png'
 $bitmap.Save((Join-Path $dir $name),[Drawing.Imaging.ImageFormat]::Png)
 $bitmap.Dispose()
 $script:count++
 $lines=foreach($r in $refs){
     $r[1]=(([double]$r[1]-$lo)/($hi-$lo)).ToString('F7',[Globalization.CultureInfo]::InvariantCulture)
     $r -join ' '
 }
 return $m.Groups[1].Value+'texture "'+$name+'" base'+$m.Groups[3].Value+$m.Groups[5].Value+$m.Groups[6].Value+($lines -join "`n")+"`n"
})
if($count -lt 10){throw "Only $count Olsen road textures were painted"}
[IO.File]::WriteAllText((Resolve-Path -LiteralPath $Mesh).Path,$src)
Write-Host "Baked $count Olsen pavement strips. Zero extra faces."
