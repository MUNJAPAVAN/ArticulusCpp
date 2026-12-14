param(
    [switch]$Launch
)

$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot

try {
    $msbuildCommand = Get-Command msbuild.exe -ErrorAction SilentlyContinue
    if ($msbuildCommand) {
        $msbuildPath = $msbuildCommand.Source
    } else {
        $vswherePath = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
        if (-not (Test-Path -LiteralPath $vswherePath)) {
            throw 'Could not find MSBuild or Visual Studio Installer vswhere.exe.'
        }

        $visualStudioPath = & $vswherePath -latest -products '*' -property installationPath
        if ($LASTEXITCODE -ne 0 -or -not $visualStudioPath) {
            throw 'Could not locate a Visual Studio installation.'
        }
        $msbuildPath = Join-Path $visualStudioPath 'MSBuild\Current\Bin\MSBuild.exe'
    }

    if (-not (Test-Path -LiteralPath $msbuildPath)) {
        throw "MSBuild was not found at the discovered path: $msbuildPath"
    }

    $sdkIncludePath = Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10\Include'
    if (-not (Test-Path -LiteralPath $sdkIncludePath)) {
        throw "Windows 10 SDK include directory was not found: $sdkIncludePath"
    }

    $sdkVersion = Get-ChildItem -LiteralPath $sdkIncludePath -Directory |
        Where-Object { $_.Name -match '^\d+\.\d+\.\d+\.\d+$' } |
        Sort-Object { [Version]$_.Name } -Descending |
        Select-Object -First 1 -ExpandProperty Name
    if (-not $sdkVersion) {
        throw 'No installed Windows 10 SDK version was found.'
    }

    do {
        $timestamp = Get-Date -Format 'yyyyMMdd-HHmmssfff'
        $outDir = "build\Win32\Debug-$timestamp"
    } while (Test-Path -LiteralPath $outDir)
    $intDir = "build\obj\Win32\Debug-$timestamp"
    $outDirArgument = "$outDir\"
    $intDirArgument = "$intDir\"

    $msbuildArguments = @(
        'Assignment.vcxproj'
        '/t:Build'
        '/m'
        '/v:minimal'
        '/p:Configuration=Debug'
        '/p:Platform=Win32'
        '/p:PlatformToolset=v143'
        "/p:WindowsTargetPlatformVersion=$sdkVersion"
        "/p:OutDir=$outDirArgument"
        "/p:IntDir=$intDirArgument"
    )
    & $msbuildPath @msbuildArguments
    if ($LASTEXITCODE -ne 0) {
        throw "MSBuild failed with exit code $LASTEXITCODE."
    }

    $exePath = Join-Path $outDir 'Assignment.exe'
    if (-not (Test-Path -LiteralPath $exePath)) {
        throw "MSBuild succeeded but the executable was not found: $exePath"
    }

    Copy-Item -LiteralPath 'glut32.dll' -Destination $outDir -Force
    $displayPath = ".\$exePath"
    Write-Output "Executable: $displayPath"

    if ($Launch) {
        Start-Process -FilePath $displayPath
    }
} finally {
    Pop-Location
}
