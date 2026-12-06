param([Parameter(Mandatory)][string]$OutputPath)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$bitmap = [Drawing.Bitmap]::new(1120,410)
$graphics = [Drawing.Graphics]::FromImage($bitmap)
$graphics.SmoothingMode = 'AntiAlias'
$graphics.TextRenderingHint = 'AntiAliasGridFit'
$body = [Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml('#1B2C3C'))
$cell = [Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml('#294966'))
$white = [Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml('#EDF6FF'))
$line = [Drawing.Pen]::new([Drawing.ColorTranslator]::FromHtml('#75BBED'), 2)
$font = [Drawing.Font]::new('Arial', 22, [Drawing.FontStyle]::Bold, [Drawing.GraphicsUnit]::Pixel)
$caption = [Drawing.Font]::new('Arial', 25, [Drawing.FontStyle]::Bold, [Drawing.GraphicsUnit]::Pixel)
function Text($value,$x,$y,$face=$font) {
    $graphics.DrawString($value,$face,$white,[single]$x,[single]$y)
}
function Button($value,$x,$y) {
    $graphics.FillEllipse($cell,$x,$y,53,53)
    Text $value ($x+8) ($y+12)
}
try {
    $graphics.FillEllipse($body,342,152,220,210)
    $graphics.FillEllipse($body,558,152,220,210)
    $graphics.FillRectangle($body,430,145,260,150)
    $graphics.FillRectangle($cell,389,121,116,43)
    $graphics.FillRectangle($cell,616,121,116,43)
    $graphics.FillRectangle($cell,389,75,116,39)
    $graphics.FillRectangle($cell,616,75,116,39)
    Text 'L1 / LB' 408 126
    Text 'R1 / RB' 631 126
    Text 'L2 / LT' 408 78
    Text 'R2 / RT' 631 78
    Text 'Brake' 198 77 $caption
    Text 'Clutch' 198 126 $caption
    Text 'Throttle' 834 77 $caption
    Text 'Coach' 834 126 $caption
    $graphics.DrawLine($line,296,98,381,98)
    $graphics.DrawLine($line,296,146,381,146)
    $graphics.DrawLine($line,740,98,823,98)
    $graphics.DrawLine($line,740,146,823,146)
    Button 'Y / T' 643 169
    Button 'X / S' 588 224
    Button 'B / O' 698 224
    Button 'A / X' 643 279
    $graphics.FillEllipse($cell,411,182,60,60)
    $graphics.DrawEllipse($line,419,190,44,44)
    $graphics.FillEllipse($cell,522,260,60,60)
    $graphics.DrawEllipse($line,530,268,44,44)
    Text 'Left stick  Steer' 24 194 $caption
    $graphics.DrawLine($line,229,211,403,211)
    Text 'Y / Triangle  Look back' 814 179
    Text 'B / Circle  Shift up' 814 229
    Text 'X / Square  Shift down' 814 277
    Text 'A / Cross  Handbrake' 814 325
    $graphics.DrawLine($line,700,197,804,197)
    $graphics.DrawLine($line,755,247,804,247)
    $graphics.DrawLine($line,613,281,613,371)
    $graphics.DrawLine($line,613,371,792,371)
    $graphics.DrawLine($line,792,371,792,295)
    $graphics.DrawLine($line,792,295,804,295)
    $graphics.DrawLine($line,700,306,777,306)
    $graphics.DrawLine($line,777,306,777,343)
    $graphics.DrawLine($line,777,343,804,343)
    $bitmap.Save($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputPath),[Drawing.Imaging.ImageFormat]::Png)
} finally {
    $caption.Dispose()
    $font.Dispose()
    $line.Dispose()
    $white.Dispose()
    $cell.Dispose()
    $body.Dispose()
    $graphics.Dispose()
    $bitmap.Dispose()
}

