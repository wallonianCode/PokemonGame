
param(
    [string]$StructureFile = ".\structure.txt",
    [string]$Destination = "."
)

$lines = Get-Content $StructureFile

# Stack containing the directory path at each depth.
$directoryStack = @()

foreach ($line in $lines) {

    if ([string]::IsNullOrWhiteSpace($line)) {
        continue
    }

    # Determine depth from the number of leading tab characters.
    $depth = $line.Length - $line.TrimStart("`t").Length

    # Extract the entry name.
    $name = $line.Trim()

    # Keep only the parent directories at shallower depths.
    $directoryStack = @($directoryStack | Select-Object -First $depth)

    # Construct the relative path.
    $relativePath = @($directoryStack) + @($name)
    $fullPath = Join-Path $Destination ($relativePath -join '\')

    # Determine whether this is a file or directory.
    if ([IO.Path]::HasExtension($name)) {
        New-Item -ItemType File -Path $fullPath -Force | Out-Null
        Write-Host "File:      $fullPath"
    }
    else {
        New-Item -ItemType Directory -Path $fullPath -Force | Out-Null
        Write-Host "Directory: $fullPath"

        # Add the directory to the stack.
        $directoryStack += $name
    }
}


