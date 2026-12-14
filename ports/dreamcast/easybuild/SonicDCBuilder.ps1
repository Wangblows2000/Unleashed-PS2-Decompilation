# Sonic Unleashed for Dreamcast - easy builder for Windows (self-contained zip). Started by BUILD-WINDOWS.bat.
# The build runs in a WSL2 distro "SonicDCBuilder" imported from rootfs.tar.gz in this folder (first run only); the
# distro holds the toolchain, python and every tool, so Windows needs no Python and no Docker. You supply only your own
# PS2 game (ISO or folder). Same controls as easybuild.py.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
[System.Windows.Forms.Application]::EnableVisualStyles()

$Here = Split-Path -Parent $MyInvocation.MyCommand.Path
$Distro = 'SonicDCBuilder'
$InstallDir = Join-Path $env:LOCALAPPDATA 'SonicDCBuilder'
$RootTar = Join-Path $Here 'rootfs.tar.gz'
$BundleVersion = ''
if (Test-Path (Join-Path $Here 'VERSION.txt')) { $BundleVersion = (Get-Content (Join-Path $Here 'VERSION.txt') -Raw).Trim() }
$OutDir = Join-Path $env:USERPROFILE 'UnleashedDC-disc'
$LogPath = Join-Path $env:LOCALAPPDATA 'SonicDCBuilder-build.log'
$Jobs = [Math]::Max(1, [Math]::Min(4, [Environment]::ProcessorCount))
# 32-bit PowerShell on 64-bit Windows sees System32 redirected (no wsl.exe there): use Sysnative
$Wsl = Join-Path $env:WINDIR 'System32\wsl.exe'
if (Test-Path (Join-Path $env:WINDIR 'Sysnative\wsl.exe')) { $Wsl = Join-Path $env:WINDIR 'Sysnative\wsl.exe' }

function Invoke-WslQuick([string]$ArgLine) {
    # short wsl.exe call -> @{Code; Out}; wsl.exe's own messages are UTF-16 unless WSL_UTF8=1, NULs stripped either way
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $Wsl; $psi.Arguments = $ArgLine
    $psi.UseShellExecute = $false; $psi.CreateNoWindow = $true
    $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true
    $psi.EnvironmentVariables['WSL_UTF8'] = '1'
    try { $p = [System.Diagnostics.Process]::Start($psi) } catch { return @{ Code = -1; Out = $_.Exception.Message } }
    $o = $p.StandardOutput.ReadToEnd() + $p.StandardError.ReadToEnd()
    $p.WaitForExit()
    return @{ Code = $p.ExitCode; Out = ($o -replace "`0", '') }
}

function Test-WslReady {
    if (-not (Test-Path $Wsl)) { return $false }
    return ((Invoke-WslQuick '--status').Code -eq 0)
}

function ConvertTo-WslPath([string]$p) {
    $full = [System.IO.Path]::GetFullPath($p)
    if ($full -notmatch '^([A-Za-z]):\\(.*)$') { throw "Please put the game on a drive with a letter (like C:\...), not $p" }
    return '/mnt/' + $Matches[1].ToLower() + '/' + ($Matches[2] -replace '\\', '/')
}

# ------------------------------------------------------------------ background job (own runspace)
$JobScript = {
    param($q, $state, $Wsl, $Distro, $InstallDir, $RootTar, $BundleVersion, $BuildArgs, $LogPath)
    $sw = New-Object System.IO.StreamWriter($LogPath, $false)
    $sw.AutoFlush = $true
    function Say([string]$s) { $q.Enqueue($s); $sw.WriteLine($s) }
    function Run([string]$ArgLine) {
        $psi = New-Object System.Diagnostics.ProcessStartInfo
        $psi.FileName = $Wsl; $psi.Arguments = $ArgLine
        $psi.UseShellExecute = $false; $psi.CreateNoWindow = $true
        $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true
        $psi.StandardOutputEncoding = [System.Text.Encoding]::UTF8
        $psi.StandardErrorEncoding = [System.Text.Encoding]::UTF8
        $psi.EnvironmentVariables['WSL_UTF8'] = '1'
        $p = [System.Diagnostics.Process]::Start($psi)
        $err = $p.StandardError.ReadToEndAsync()
        while ($null -ne ($line = $p.StandardOutput.ReadLine())) { Say ($line -replace "`0", '') }
        $p.WaitForExit()
        foreach ($l in (($err.Result -replace "`0", '') -split "`r?`n")) { if ($l.Trim()) { Say $l } }
        return $p.ExitCode
    }
    try {
        # first run (or a newer zip): import the build tools as the WSL distro
        $names = @()
        $lp = New-Object System.Diagnostics.ProcessStartInfo
        $lp.FileName = $Wsl; $lp.Arguments = '--list --quiet'; $lp.UseShellExecute = $false; $lp.CreateNoWindow = $true
        $lp.RedirectStandardOutput = $true
        # UTF-8 with NULs stripped reads both the UTF-16 (older wsl.exe) and the WSL_UTF8=1 spelling
        $lp.StandardOutputEncoding = [System.Text.Encoding]::UTF8; $lp.EnvironmentVariables['WSL_UTF8'] = '1'
        $lpp = [System.Diagnostics.Process]::Start($lp); $names = ($lpp.StandardOutput.ReadToEnd() -replace "`0", '') -split "`r?`n" | ForEach-Object { $_.Trim() }; $lpp.WaitForExit()
        $installed = $names -contains $Distro
        if ($installed) {
            $v = New-Object System.Diagnostics.ProcessStartInfo
            $v.FileName = $Wsl; $v.Arguments = "-d $Distro -u root --exec /bin/cat /opt/sonicdc/VERSION"
            $v.UseShellExecute = $false; $v.CreateNoWindow = $true; $v.RedirectStandardOutput = $true
            $vp = [System.Diagnostics.Process]::Start($v); $cur = $vp.StandardOutput.ReadToEnd().Trim(); $vp.WaitForExit()
            if ($BundleVersion -and $cur -ne $BundleVersion) {
                Say "Updating the build tools ($cur -> $BundleVersion); the next build starts from scratch."
                Run "--unregister $Distro" | Out-Null
                $installed = $false
            }
        }
        if (-not $installed) {
            if (-not (Test-Path $RootTar)) { throw "rootfs.tar.gz is missing next to this script. Unzip the whole zip file first." }
            Say 'First run: installing the build tools into WSL (a few minutes)...'
            New-Item -ItemType Directory -Force -Path $InstallDir | Out-Null
            $c = Run "--import $Distro `"$InstallDir`" `"$RootTar`" --version 2"
            if ($c -ne 0) { throw "Installing the build tools failed (wsl --import, exit $c). WSL2 needs virtualization enabled in the BIOS." }
        }
        Say ('== Build: ' + $BuildArgs)
        $c = Run ("-d $Distro -u root --cd / --exec /usr/local/bin/sonicdc-build " + $BuildArgs)
        if ($c -ne 0) { throw "The build failed (exit $c). Scroll up in the log for the first error. Full log: $LogPath" }
        $state.Result = 'ok'
    } catch {
        Say ('ERROR: ' + $_.Exception.Message)
        $state.Error = $_.Exception.Message
    } finally {
        $sw.Close()
    }
}

# ------------------------------------------------------------------ window
$form = New-Object System.Windows.Forms.Form
$form.Text = 'Sonic Unleashed for Dreamcast - Easy Builder'
$form.ClientSize = New-Object System.Drawing.Size(780, 640)
$form.StartPosition = 'CenterScreen'
$big = New-Object System.Drawing.Font('Segoe UI', 13, [System.Drawing.FontStyle]::Bold)
$norm = New-Object System.Drawing.Font('Segoe UI', 10)

function New-Ctl($type, $text, $x, $y, $w, $h, $font) {
    $c = New-Object $type
    $c.Text = $text; $c.Location = New-Object System.Drawing.Point($x, $y); $c.Size = New-Object System.Drawing.Size($w, $h)
    if ($font) { $c.Font = $font }
    $form.Controls.Add($c)
    return $c
}

# WSL missing: one instruction + one button
$wslPanel = New-Object System.Windows.Forms.Panel
$wslPanel.Location = New-Object System.Drawing.Point(0, 0); $wslPanel.Size = New-Object System.Drawing.Size(780, 640)
$wl = New-Object System.Windows.Forms.Label
$wl.Text = "Windows needs WSL (a free Microsoft component) once.`r`n`r`nClick the button below, allow it, restart your PC, then open BUILD-WINDOWS.bat again."
$wl.Font = $big; $wl.Location = New-Object System.Drawing.Point(30, 60); $wl.Size = New-Object System.Drawing.Size(720, 160)
$wb = New-Object System.Windows.Forms.Button
$wb.Text = 'Install WSL'; $wb.Font = $big; $wb.Location = New-Object System.Drawing.Point(260, 250); $wb.Size = New-Object System.Drawing.Size(260, 60)
$wb.Add_Click({
    try {
        Start-Process -FilePath 'powershell.exe' -Verb RunAs -ArgumentList '-NoProfile', '-Command',
            'wsl.exe --install --no-distribution; if ($LASTEXITCODE -ne 0) { wsl.exe --install }; Write-Host; Write-Host ''Now restart your PC.''; pause'
    } catch { [System.Windows.Forms.MessageBox]::Show('Installing WSL needs administrator rights: ' + $_.Exception.Message) | Out-Null }
})
$wslPanel.Controls.Add($wl); $wslPanel.Controls.Add($wb)

$null = New-Ctl System.Windows.Forms.Label 'Step 1: pick YOUR Sonic Unleashed PS2 game' 20 12 740 28 $big
$bIso = New-Ctl System.Windows.Forms.Button 'Pick ISO file' 150 44 220 40 $big
$bDir = New-Ctl System.Windows.Forms.Button 'Pick game folder' 400 44 220 40 $big
$sel = New-Ctl System.Windows.Forms.Label 'Nothing picked yet' 20 90 740 22 $norm
$sel.TextAlign = 'MiddleCenter'
$null = New-Ctl System.Windows.Forms.Label 'Step 2: choose your disc type' 20 118 740 28 $big
$bGdi = New-Ctl System.Windows.Forms.Button "Make GDI`r`n(best for emulators / GDEMU)" 90 150 290 70 $big
$bCdi = New-Ctl System.Windows.Forms.Button "Make CDI`r`n(burn a CD-R)" 400 150 290 70 $big
$bGdi.Enabled = $false; $bCdi.Enabled = $false
$dev = New-Ctl System.Windows.Forms.CheckBox 'Include developer debug tools (slower)' 250 226 320 24 $norm
$dev.Checked = $false
$null = New-Ctl System.Windows.Forms.Label 'Step 3: wait. The first build takes many hours. You can leave the computer on.' 20 254 740 22 $norm
$bar = New-Ctl System.Windows.Forms.ProgressBar '' 40 278 700 20 $null
$bar.Minimum = 0; $bar.Maximum = 100
$status = New-Ctl System.Windows.Forms.Label '' 20 300 740 20 $norm
$log = New-Ctl System.Windows.Forms.TextBox '' 10 322 760 260 (New-Object System.Drawing.Font('Consolas', 9))
$log.Multiline = $true; $log.ReadOnly = $true; $log.ScrollBars = 'Both'; $log.WordWrap = $false
$log.Size = New-Object System.Drawing.Size(760, 260)   # after Multiline (a single-line box clamps its height)
$done = New-Ctl System.Windows.Forms.Label '' 20 592 520 36 $big
$done.ForeColor = [System.Drawing.Color]::DarkGreen
$bOpen = New-Ctl System.Windows.Forms.Button 'Open folder' 560 590 180 40 $big
$bOpen.Visible = $false
$bOpen.Add_Click({ Start-Process explorer.exe $OutDir })

$script:src = $null; $script:isIso = $false; $script:busy = $false
$script:q = New-Object 'System.Collections.Concurrent.ConcurrentQueue[string]'
$script:state = [hashtable]::Synchronized(@{})
$script:ps = $null; $script:handle = $null

function Select-Game([bool]$iso) {
    if ($script:busy) { return }
    if ($iso) {
        $d = New-Object System.Windows.Forms.OpenFileDialog
        $d.Title = 'Pick the ISO file'; $d.Filter = 'PS2 disc image (*.iso)|*.iso|All files (*.*)|*.*'
        if ($d.ShowDialog() -ne 'OK') { return }
        $p = $d.FileName
    } else {
        $d = New-Object System.Windows.Forms.FolderBrowserDialog
        $d.Description = 'Pick the Sonic Unleashed PS2 game folder (it holds SLUS_218.46 and PS2ROOT)'
        if ($d.ShowDialog() -ne 'OK') { return }
        $p = $d.SelectedPath
        $root = $null
        foreach ($c in @($p) + @(Get-ChildItem -LiteralPath $p -Directory -ErrorAction SilentlyContinue | ForEach-Object { $_.FullName }) + @(Split-Path -Parent $p)) {
            if ($c -and (Test-Path -LiteralPath (Join-Path $c 'SLUS_218.46')) -and (Test-Path -LiteralPath (Join-Path $c 'PS2ROOT\ONEPS2.AFS'))) { $root = $c; break }
        }
        if (-not $root) {
            [System.Windows.Forms.MessageBox]::Show("That folder is not the Sonic Unleashed PS2 disc.`r`nIt must contain SLUS_218.46 and a PS2ROOT folder.", 'Wrong folder') | Out-Null
            return
        }
        $p = $root
    }
    try { $null = ConvertTo-WslPath $p } catch { [System.Windows.Forms.MessageBox]::Show($_.Exception.Message) | Out-Null; return }
    $script:src = $p; $script:isIso = $iso
    $sel.Text = $p
    $bGdi.Enabled = $true; $bCdi.Enabled = $true
}
$bIso.Add_Click({ Select-Game $true })
$bDir.Add_Click({ Select-Game $false })

function Start-Build([string]$kind) {
    if ($script:busy -or -not $script:src) { return }
    $drive = (Split-Path -Qualifier $InstallDir)
    $free = (Get-PSDrive -Name $drive.TrimEnd(':')).Free
    $msg = "Build a $($kind.ToUpper()) now?`r`nIt needs about 40 GB free disk space on $drive and many hours."
    if ($free -lt 40GB) { $msg += "`r`n`r`nWARNING: only {0:N0} GB free on $drive." -f ($free / 1GB) }
    if ([System.Windows.Forms.MessageBox]::Show($msg, 'Start?', 'YesNo') -ne 'Yes') { return }
    New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
    $opt = if ($script:isIso) { '--iso' } else { '--folder' }
    $a = "$opt `"$(ConvertTo-WslPath $script:src)`" --$kind --out `"$(ConvertTo-WslPath $OutDir)`" --jobs $Jobs"
    if ($dev.Checked) { $a += ' --debug-tools' }
    $script:busy = $true
    $bGdi.Enabled = $false; $bCdi.Enabled = $false; $bIso.Enabled = $false; $bDir.Enabled = $false
    $done.Text = ''; $bOpen.Visible = $false; $log.Clear()
    $bar.Style = 'Marquee'
    $script:state.Clear()
    $script:ps = [PowerShell]::Create()
    $null = $script:ps.AddScript($JobScript).AddArgument($script:q).AddArgument($script:state).AddArgument($Wsl).AddArgument($Distro).AddArgument($InstallDir).AddArgument($RootTar).AddArgument($BundleVersion).AddArgument($a).AddArgument($LogPath)
    $script:handle = $script:ps.BeginInvoke()
    $timer.Start()
}
$bGdi.Add_Click({ Start-Build 'gdi' })
$bCdi.Add_Click({ Start-Build 'cdi' })

$timer = New-Object System.Windows.Forms.Timer
$timer.Interval = 200
$timer.Add_Tick({
    $line = $null; $n = 0; $sb = New-Object System.Text.StringBuilder
    while ($n -lt 2000 -and $script:q.TryDequeue([ref]$line)) {
        $null = $sb.AppendLine($line); $n++
        if ($line -match '^\s*extracting\s+(\d+)%') { $bar.Style = 'Continuous'; $bar.Value = [Math]::Min(100, [int]$Matches[1]) }
        elseif ($line -match '^(== |Extracted )') { $bar.Style = 'Marquee' }
        if ($line.Trim()) { $status.Text = if ($line.Length -gt 110) { $line.Substring(0, 110) } else { $line } }
    }
    if ($sb.Length) {
        if ($log.TextLength -gt 1500000) { $log.Text = $log.Text.Substring(750000) }
        $log.AppendText($sb.ToString())
    }
    if ($script:handle -and $script:handle.IsCompleted -and $script:q.IsEmpty) {
        $timer.Stop()
        try { $script:ps.EndInvoke($script:handle) | Out-Null } catch { }
        $script:ps.Dispose(); $script:handle = $null
        $script:busy = $false
        $bar.Style = 'Continuous'
        $bIso.Enabled = $true; $bDir.Enabled = $true; $bGdi.Enabled = $true; $bCdi.Enabled = $true
        if ($script:state.Result -eq 'ok') {
            $bar.Value = 100
            $done.Text = "Done! Your disc is in: $OutDir"
            $bOpen.Visible = $true
        } else {
            $bar.Value = 0
            $e = $script:state.Error; if (-not $e) { $e = 'Unknown error (see the log).' }
            [System.Windows.Forms.MessageBox]::Show($e, 'Build failed') | Out-Null
        }
    }
})

$form.Add_Shown({
    if (-not (Test-WslReady)) {
        foreach ($c in @($form.Controls)) { $c.Visible = $false }
        $form.Controls.Add($wslPanel); $wslPanel.BringToFront()
    }
})
$form.Add_FormClosing({
    if ($script:busy -and [System.Windows.Forms.MessageBox]::Show('A build is running. Stop it and close?', 'Close', 'YesNo') -ne 'Yes') { $_.Cancel = $true; return }
    if ($script:busy) { Invoke-WslQuick "--terminate $Distro" | Out-Null }
})
[void]$form.ShowDialog()
