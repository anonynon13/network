# Computer Networks lab - assignment downloader
#
# Run in PowerShell, from the folder where you want the files:
#     irm https://raw.githubusercontent.com/anonynon13/network/main/get.ps1 | iex
#
# It shows the list of assignments, asks for a number, and downloads
# every file of that assignment into a folder in the current directory.

& {
    $ErrorActionPreference = 'Stop'
    $ProgressPreference = 'SilentlyContinue'   # the progress bar makes downloads very slow
    [Net.ServicePointManager]::SecurityProtocol =
        [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12

    $repo   = 'anonynon13/network'
    $branch = 'main'
    $zipUrl = "https://github.com/$repo/archive/refs/heads/$branch.zip"
    $work   = Join-Path ([IO.Path]::GetTempPath()) ('cn_' + [Guid]::NewGuid().ToString('N').Substring(0, 8))

    try {
        # Get the whole repository as one zip (it is small) and unpack it in a temp folder
        Write-Host "`nFetching assignment list..." -ForegroundColor Cyan
        New-Item -ItemType Directory -Path $work | Out-Null
        $zip = Join-Path $work 'repo.zip'
        Invoke-WebRequest -Uri $zipUrl -OutFile $zip -UseBasicParsing
        Expand-Archive -Path $zip -DestinationPath $work
        $root = Get-ChildItem -Path $work -Directory | Select-Object -First 1

        # Build the menu: "Assignment_07_Selective_Repeat" becomes "7. Selective Repeat"
        $items = @()
        $other = @()
        foreach ($f in (Get-ChildItem -Path $root.FullName -Directory | Sort-Object Name)) {
            if ($f.Name -match '^Assignment_(\d+)_*(.*)$') {
                $items += New-Object psobject -Property @{
                    Number = [int]$Matches[1]; Title = ($Matches[2] -replace '_', ' '); Folder = $f }
            }
            else { $other += $f }
        }
        $next = 1
        if ($items.Count) { $next = ($items | Measure-Object Number -Maximum).Maximum + 1 }
        foreach ($f in $other) {
            $items += New-Object psobject -Property @{ Number = $next; Title = $f.Name; Folder = $f }
            $next++
        }
        if (-not $items.Count) { Write-Host 'No assignment folders found.' -ForegroundColor Red; return }

        Write-Host "`n===== COMPUTER NETWORKS LAB =====" -ForegroundColor Yellow
        foreach ($i in $items) { Write-Host ('{0,3}. {1}' -f $i.Number, $i.Title) }

        # Ask until we get at least one valid number
        $picked = @()
        while (-not $picked.Count) {
            $answer = Read-Host "`nEnter assignment number (several: 3,4,10 | A = all | Q = quit)"
            if ($null -eq $answer) { return }
            $answer = $answer.Trim()
            if ($answer -eq '') { continue }
            if ($answer -match '^[qQ]') { Write-Host 'Nothing downloaded.'; return }
            if ($answer -match '^[aA]') { $picked = $items; break }

            foreach ($token in ($answer -split '[,\s]+' | Where-Object { $_ })) {
                $match = $null
                if ($token -match '^\d+$') { $match = $items | Where-Object { $_.Number -eq [int]$token } }
                if ($match) { $picked += $match }
                else { Write-Host "  '$token' is not in the list." -ForegroundColor Red }
            }
        }

        # Copy the chosen folders into the current directory
        $here = (Get-Location).ProviderPath
        foreach ($p in $picked) {
            Copy-Item -Path $p.Folder.FullName -Destination $here -Recurse -Force
            $dest = Join-Path $here $p.Folder.Name
            Write-Host ("`nAssignment {0} - {1}" -f $p.Number, $p.Title) -ForegroundColor Green
            Get-ChildItem -Path $dest -File -Recurse | ForEach-Object { Write-Host "    $($_.Name)" }
            Write-Host "  saved in: $dest"
        }
        Write-Host "`nDone." -ForegroundColor Cyan
    }
    catch {
        Write-Host "`nDownload failed: $($_.Exception.Message)" -ForegroundColor Red
    }
    finally {
        if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue }
    }
}
