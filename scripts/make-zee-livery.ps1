param([Parameter(Mandatory)][string]$CarDirectory)
Add-Type -AssemblyName System.Drawing
$base=Join-Path $CarDirectory 'sc-kanagawa-z35gts.png'
$source=[Drawing.Bitmap]::new($base)
$skin=[Drawing.Bitmap]::new($source.Width,$source.Height)
$g=[Drawing.Graphics]::FromImage($skin)
$g.DrawImageUnscaled($source,0,0)
$g.SmoothingMode='AntiAlias'
$g.ScaleTransform($source.Width/2048.0,$source.Height/2048.0)
function Shape($hex,$points,$alpha=220){
    $p=[Drawing.PointF[]]$(for($i=0;$i -lt $points.Length;$i+=2){
        [Drawing.PointF]::new($points[$i],$points[$i+1])
    })
    $brush=[Drawing.SolidBrush]::new([Drawing.Color]::FromArgb($alpha,[Drawing.ColorTranslator]::FromHtml($hex)))
    $g.FillPolygon($brush,$p);$brush.Dispose()
}
function Word($text,$x,$y,$size,$color){
    $font=[Drawing.FontFamily]::new('Arial')
    $path=[Drawing.Drawing2D.GraphicsPath]::new()
    $path.AddString($text,$font,3,$size,[Drawing.PointF]::new($x,$y),[Drawing.StringFormat]::GenericTypographic)
    $pen=[Drawing.Pen]::new([Drawing.ColorTranslator]::FromHtml('#071C40'),$size*.11)
    $pen.LineJoin='Round';$g.DrawPath($pen,$path)
    $brush=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($color))
    $g.FillPath($brush,$path)
    $brush.Dispose();$pen.Dispose();$path.Dispose();$font.Dispose()
}
foreach($flipped in @($false,$true)){
    $state=$g.Save()
    if($flipped){$g.TranslateTransform(0,2655);$g.ScaleTransform(1,-1)}
    Shape '#145AB5' @(298,1747,576,1694,809,1707,1130,1682,1354,1739,1521,1741,1816,1813,1816,1998,299,1998)
    Shape '#104291' @(301,1842,500,1808,795,1867,1050,1882,1340,1848,1570,1851,1816,1922,1816,1998,299,1998)
    Shape '#E8F2F8' @(300,1886,555,1787,678,1784,647,1810,966,1771,890,1815,708,1843,589,1830,403,1876)
    Shape '#38C4F0' @(524,1989,778,1899,1024,1904,1240,1836,1186,1887,1530,1835,1440,1894,1205,1950,1010,1940,783,1996)
    Shape '#E83092' @(300,1772,574,1697,807,1712,1121,1689,1356,1742,1520,1744,1810,1817,1810,1830,1506,1759,1349,1758,1124,1709,809,1732,573,1716,300,1794)
    Shape '#F8F3E8' @(1255,1744,1315,1756,1315,1824,1255,1812) 255
    $g.Restore($state)
    $state=$g.Save()
    if($flipped){$g.TranslateTransform(2045,2655);$g.RotateTransform(180)}
    $tx=if($flipped){794}else{830}
    Word 'DRIFT SCHOOL' $tx 1775 62 '#F8FAFF'
    Word 'CAR CONTROL PROGRAM' ($tx+12) 1848 25 '#E3F5FF'
    Word '01' $(if($flipped){735}else{1260}) 1756 37 '#F9FCFF'
    $g.Restore($state)
}
Shape '#1555A5' @(1384,1086,1671,1102,1778,1150,1790,1238,1510,1175,1310,1173)
Shape '#E7F5FA' @(1361,1108,1533,1110,1713,1150,1773,1194,1668,1164,1577,1160,1434,1137)
Shape '#EF378D' @(1393,1132,1551,1142,1713,1183,1779,1216,1712,1198,1550,1156)
$skin.Save((Join-Path $CarDirectory 'sc-kanagawa-z35gts-drift-school.png'),[Drawing.Imaging.ImageFormat]::Png)
$g.Dispose();$skin.Dispose();$source.Dispose()
