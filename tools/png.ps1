param($i,$o,$x=0,$y=0,$w=0,$h=0,$z=1)
Add-Type -AssemblyName System.Drawing
$b=[Drawing.Bitmap]::new((Resolve-Path $i).Path); if($w -eq 0){$w=$b.Width;$h=$b.Height}
$r=[Drawing.Bitmap]::new([int]($w*$z),[int]($h*$z)); $g=[Drawing.Graphics]::FromImage($r); $g.InterpolationMode='NearestNeighbor'; $g.PixelOffsetMode='Half'
$g.DrawImage($b,[Drawing.Rectangle]::new(0,0,$w*$z,$h*$z),[Drawing.Rectangle]::new($x,$y,$w,$h),'Pixel'); $r.Save((Join-Path (Get-Location) $o)); $b.Dispose()
