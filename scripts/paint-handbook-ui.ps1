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
        $graphics.Clear([Drawing.Color]::FromArgb(21, 25, 25))
        $pitch = [Math]::Max(12, [int]($height/28))
        for ($x = 0; $x -lt $width; $x += $pitch) { $graphics.DrawLine($grid,$x,0,$x,$height) }
        for ($y = 0; $y -lt $height; $y += $pitch) { $graphics.DrawLine($grid,0,$y,$width,$y) }
        $graphics.FillRectangle($accent,0,0,$width,[Math]::Max(3,[int]($height*.011)))
        for ($row = 0; $row -lt 2; $row++) {
            for ($col = 0; $col -lt 10; $col++) {
                if (($row + $col) % 2 -eq 0) {
                    $graphics.FillRectangle($checker,$width-(11-$col)*$pitch,$height-(3-$row)*$pitch,$pitch,$pitch)
                }
            }
        }
        $canvas.Save($asset.FullName,[Drawing.Imaging.ImageFormat]::Jpeg)
    } finally {
        $graphics.Dispose(); $canvas.Dispose(); $grid.Dispose(); $accent.Dispose(); $checker.Dispose()
    }
}

$trackDirectory = Join-Path $directory.Parent.Parent.FullName 'tracks/circuit/school-skidpad'
$signs = [ordered]@{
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
    $title = [Drawing.Font]::new('Arial',37,[Drawing.FontStyle]::Bold)
    $subtitle = [Drawing.Font]::new('Arial',14,[Drawing.FontStyle]::Bold)
    try {
        $graphics.Clear([Drawing.Color]::FromArgb(21,25,25))
        $graphics.FillRectangle([Drawing.Brushes]::Gold,0,0,512,9)
        $graphics.DrawString($signs[$key][0],$title,[Drawing.Brushes]::White,18,19)
        $graphics.DrawString($signs[$key][1],$subtitle,[Drawing.Brushes]::Gold,22,91)
        $canvas.Save((Join-Path $trackDirectory "campus-$key.png"),[Drawing.Imaging.ImageFormat]::Png)
    } finally {
        $graphics.Dispose(); $canvas.Dispose(); $title.Dispose(); $subtitle.Dispose()
    }
}
