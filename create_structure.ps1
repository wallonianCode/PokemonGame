# defines the input parameters of the script.
# assigns default values to them.

#.\Create-Structure.ps1 -StructureFile ".\myStructure.txt" -Destination "C:\Projects"
param(
    [string]$StructureFile = ".\structure.txt",
    [string]$Destination = "."
)

# Read all lines from the structure file.
$lines = Get-Content -LiteralPath $StructureFile

# Stack containing the parent directory names.
# Initialization to empty.
$directoryStack = @()


foreach ($line in $lines) {

    # Skip empty lines.
    # [string] references the .NET class string
    if ([string]::IsNullOrWhiteSpace($line)) {
        continue
    }

    # Determine indentation depth (number of leading tabs).
    # TrimStart removes characters from the beginning of a string
    $depth = $line.Length - $line.TrimStart("`t").Length

    # Extract the entry name and remove the trailing slash.
    # Trim() removes whitespace characters from the beginning and end of a string
    # TrimEnd('/') removes specified character from the end of the string.
    $name = $line.Trim().TrimEnd('/')

    # Validate the entry name.
    if ([string]::IsNullOrWhiteSpace($name)) {
        throw "Invalid entry in structure file: $line"
    }

    # Remove directories from the stack that are no longer parents.
    if ($depth -gt $directoryStack.Count) {
        throw "Invalid indentation at entry: $line"
    }

    # limits the stack to its $depth first entries; removes the rest.
    $directoryStack = @(
        $directoryStack | Select-Object -First $depth
    )

    # Construct the full path.
    # The '+' operator concatenates arrays
    $relativePath = @($directoryStack) + @($name)
    # The -join operator combines array elements into a single string 
    # using the specified separator.
    # Join-Path concatenates two filesystems path components
    $fullPath = Join-Path $Destination ($relativePath -join '\')

    # Determine whether the entry is a directory or a file.
    # TrimEnd() removes trailing whitespace characters
    $isDirectory = $line.TrimEnd().EndsWith('/')

    if ($isDirectory) {

        # Create directory.
        New-Item -ItemType Directory -Path $fullPath -Force |
            Out-Null

        Write-Host "Directory: $fullPath"

        # Add the directory to the stack.
        $directoryStack += $name
    }
    else {

        # Create parent directories if necessary.
        # Theoretically, we should not need this.
        $parentPath = Split-Path -Parent $fullPath

        if (-not (Test-Path -LiteralPath $parentPath)) {
            New-Item -ItemType Directory -Path $parentPath -Force |
                Out-Null
        }

        # Create file.
        # Checks if the file does not already exists before creating
        if (-not (Test-Path -LiteralPath $fullPath)) {
            New-Item -ItemType File -Path $fullPath |
                Out-Null
        }

        Write-Host "File:      $fullPath"
    }
}

Write-Host "`nDirectory structure successfully created."



