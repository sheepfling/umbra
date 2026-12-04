param(
  [Parameter(Mandatory = $true)]
  [string] $TckExecutable,
  [Parameter(Mandatory = $true)]
  [string] $ProcessFixture,
  [string] $FomPath,
  [ValidateSet("evoked", "immediate")]
  [string] $CallbackModel = "evoked",
  [string] $ProviderId = "current-process",
  [int] $TimeoutMilliseconds = 5000
)

if (-not $FomPath) {
  $FomPath = Join-Path $PSScriptRoot "..\..\fom\p0-tck.xml"
}
$MimFomPath = Join-Path $PSScriptRoot "..\..\..\..\third_party\ieee1516.2-2025\resources\mim\HLAstandardMIM-2025.xml"

$markerDirectory = Join-Path ([System.IO.Path]::GetTempPath()) ("hla-rti-cpp-tck-" + [guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Force -Path $markerDirectory | Out-Null
$serviceReportDirectory = Join-Path $markerDirectory "service-reports"
New-Item -ItemType Directory -Force -Path $serviceReportDirectory | Out-Null
[System.IO.File]::WriteAllText(
  (Join-Path $markerDirectory "service-report-directory.txt"),
  $serviceReportDirectory + [System.Environment]::NewLine
)
[System.IO.File]::WriteAllText(
  (Join-Path $markerDirectory ($CallbackModel + ".mode")),
  "enabled" + [System.Environment]::NewLine
)
[System.IO.File]::WriteAllText(
  (Join-Path $markerDirectory "save-failure-during-connection-loss.mode"),
  "enabled" + [System.Environment]::NewLine
)
$connectionLossMarker = Join-Path $markerDirectory "receiver-loss.ok"
$connectionLossReadyMarker = Join-Path $markerDirectory "connection-loss-ready.ok"
$server = $null
try {
  $server = Start-Process -FilePath $ProcessFixture `
    -ArgumentList @("public-server-loss", $markerDirectory) `
    -PassThru -WindowStyle Hidden

  $port = $null
  for ($attempt = 0; $attempt -lt 300 -and $null -eq $port; $attempt++) {
    $portPath = Join-Path $markerDirectory "port.txt"
    if (Test-Path -LiteralPath $portPath) {
      $parsed = 0
      $contents = (Get-Content -LiteralPath $portPath -Raw).Trim()
      if ([int]::TryParse($contents, [ref]$parsed) -and $parsed -gt 0 -and $parsed -le 65535) {
        $port = $parsed
      }
    }
    if ($null -eq $port) { Start-Sleep -Milliseconds 100 }
  }
  if ($null -eq $port) {
    throw "The provider loss fixture did not publish a listening port."
  }

  $arguments = @(
    "--fom", $FomPath,
    "--mim-fom", $MimFomPath,
    "--time-implementation", "HLAinteger64Time",
    "--scenario", "cpp-tck.connection-loss-cleanup",
    "--callback-model", $CallbackModel,
    "--provider-id", $ProviderId,
    "--rti-address", "tcp://127.0.0.1:$port",
    "--federation-name", "process-execution",
    "--owner-name", "package-process-sender",
    "--member-name", "package-process-receiver",
    "--federate-type", "package-process-type",
    "--interaction-class", "HLAinteractionRoot.TckInteraction",
    "--owner-configuration-name", "package-process-sender",
    "--member-configuration-name", "package-process-receiver",
    "--connection-loss-server-managed",
    "--connection-loss-marker", $connectionLossMarker,
    "--connection-loss-ready-marker", $connectionLossReadyMarker,
    "--additional-settings", "FED_TIMEOUT_RECONNECT=0.25",
    "--timeout-ms", $TimeoutMilliseconds
  )
  & $TckExecutable @arguments
  $tckExitCode = $LASTEXITCODE
  if ($tckExitCode -ne 0) { exit $tckExitCode }

  $serverDeadline = (Get-Date).AddSeconds(30)
  while (-not $server.HasExited -and (Get-Date) -lt $serverDeadline) {
    Start-Sleep -Milliseconds 100
  }
  if (-not $server.HasExited) {
    throw "The provider loss fixture did not terminate."
  }
  if ($server.ExitCode -ne 0) {
    throw "The provider loss fixture returned exit code $($server.ExitCode)."
  }
} finally {
  if ($null -ne $server -and -not $server.HasExited) {
    Stop-Process -Id $server.Id -Force -ErrorAction SilentlyContinue
  }
  Remove-Item -LiteralPath $markerDirectory -Recurse -Force -ErrorAction SilentlyContinue
}
