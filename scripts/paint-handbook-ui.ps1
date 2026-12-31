param([Parameter(Mandatory)][string]$ImageDirectory)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$directory = Get-Item -LiteralPath $ImageDirectory
$palette = @{
    control = '#AD91EB'; options = '#FFC94C'; main = '#FFC94C'
    race = '#86B995'; stop = '#E27268'; track = '#7EB9E8'; setup = '#F29E63'
}
foreach ($asset in (Get-ChildItem -LiteralPath $directory.FullName -File | Where-Object Name -match '^splash.*\.jpg$')) {
    $source = [Drawing.Image]::FromFile($asset.FullName)
    $width = $source.Width
    $height = $source.Height
    $source.Dispose()
    $canvas = [Drawing.Bitmap]::new($width, $height)
    $graphics = [Drawing.Graphics]::FromImage($canvas)
    $grid = [Drawing.Pen]::new([Drawing.Color]::FromArgb(36, 43, 43))
    $accentColor = '#FFC94C'
    foreach ($key in @('stop','control','track','setup','race','options','main')) {
        if ($asset.BaseName.Contains($key)) { $accentColor = $palette[$key]; break }
    }
    $accent = [Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($accentColor))
    $checker = [Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(88, 92, 88))
    try {
        $graphics.Clear([Drawing.Color]::FromArgb(4, 5, 8))
        $pitch = [Math]::Max(12, [int]($height/28))
        $graphics.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $grid.Color = [Drawing.Color]::FromArgb(39,42,49)
        for ($i=-30; $i -le 30; $i++) {
            $graphics.DrawLine($grid,[float]($width*(.5+$i*.02)),0,[float]($width*(.5+$i*.075)),$height)
        }
        for ($i=0; $i -le 22; $i++) {
            $y=[float]($height*$i*$i/484)
            $graphics.DrawLine($grid,0,$y,$width,$y)
        }
        $bands = @('#00B8FF','#00FFFF','#00FF61','#FFE000')
        for ($j=0;$j -lt 4;$j++) {
            $accent.Color=[Drawing.ColorTranslator]::FromHtml($bands[$j])
            $x=[int]($width*(.66+$j*.09))
            $graphics.FillPolygon($accent,[Drawing.Point[]]@(
                [Drawing.Point]::new(($x+$pitch),0),[Drawing.Point]::new(($x+[int]($width*.09)+$pitch),0),
                [Drawing.Point]::new(($x+[int]($width*.09)),$pitch),[Drawing.Point]::new($x,$pitch)))
        }
        $canvas.Save($asset.FullName,[Drawing.Imaging.ImageFormat]::Jpeg)
    } finally {
        $graphics.Dispose(); $canvas.Dispose(); $grid.Dispose(); $accent.Dispose(); $checker.Dispose()
    }
}

$trackDirectory = Join-Path $directory.Parent.Parent.FullName 'tracks/circuit/school-skidpad'
$signs = [ordered]@{
    '4-parts' = @('4 PARTS OF A DRIFT', 'PARK HERE   /   INSTRUCTOR')
    'welcome' = @('WELCOME', 'SPEEDHERO   /   DRIFT SCHOOL')
    'donuts' = @('DONUTS', 'CONTROL   /   FIRST TO THIRD')
    'figure-8' = @('FIGURE 8', 'EXIT   /   TRANSITION')
    'full-corner' = @('FULL CORNER', 'SETUP   /   INITIATION   /   CONTROL   /   EXIT')
    'manji-2nd' = @('MANJI', 'RHYTHM   /   BLUE CONES ARE SOLID')
    'expert' = @('EXPANSION', 'EXPERT   /   PRO')
}
foreach ($key in $signs.Keys) {
    $canvas = [Drawing.Bitmap]::new(512,128)
    $graphics = [Drawing.Graphics]::FromImage($canvas)
    $title = [Drawing.Font]::new('Arial',$(if ($key -eq '4-parts') {31} else {37}),[Drawing.FontStyle]::Bold)
    $subtitle = [Drawing.Font]::new('Arial',14,[Drawing.FontStyle]::Bold)
    try {
        if ($key -eq 'welcome') {
            $graphics.Clear([Drawing.Color]::Gold)
            $format = [Drawing.StringFormat]::new()
            $format.Alignment = $format.LineAlignment = [Drawing.StringAlignment]::Center
            $graphics.DrawString('WELCOME',$title,[Drawing.Brushes]::Black,[Drawing.RectangleF]::new(0,0,512,128),$format)
            $format.Dispose()
            $canvas.Save((Join-Path $trackDirectory "campus-$key.png"),[Drawing.Imaging.ImageFormat]::Png)
            continue
        }
        $graphics.Clear([Drawing.Color]::FromArgb(21,25,25))
        $graphics.FillRectangle([Drawing.Brushes]::Gold,0,0,512,9)
        $graphics.DrawString($signs[$key][0],$title,[Drawing.Brushes]::White,18,19)
        $graphics.DrawString($signs[$key][1],$subtitle,[Drawing.Brushes]::Gold,22,91)
        $canvas.Save((Join-Path $trackDirectory "campus-$key.png"),[Drawing.Imaging.ImageFormat]::Png)
    } finally {
        $graphics.Dispose(); $canvas.Dispose(); $title.Dispose(); $subtitle.Dispose()
    }
}
