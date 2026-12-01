# 根据 templates/ 里的模板生成 VS Code 代码片段 .vscode/cpp.code-snippets
# 修改模板后重新运行：powershell -File templates/gen_snippets.ps1
$root = Split-Path -Parent $PSScriptRoot
$t = Join-Path $root 'templates'

function Section($file, $startPat, $endPat) {
    $lines = [IO.File]::ReadAllLines((Join-Path $t $file), [Text.Encoding]::UTF8)
    $s = ($lines | Select-String -SimpleMatch $startPat | Select-Object -First 1).LineNumber - 1
    $e = ($lines | Select-String -SimpleMatch $endPat | Select-Object -First 1).LineNumber - 2
    return $lines[$s..$e]
}

$acm = [IO.File]::ReadAllLines((Join-Path $t 'acm_template.cpp'), [Text.Encoding]::UTF8) | Where-Object { $_ -notmatch '^// ' }
$acm = $acm | ForEach-Object { $_.Replace('// TODO', '$0') }

$snippets = [ordered]@{
    'ACM template' = [ordered]@{ prefix = 'acm'; description = 'ACM 模式模板（含 #ifdef LOCAL freopen）'; body = @($acm) }
    'ListNode helpers' = [ordered]@{ prefix = 'listnode'; description = 'ListNode 结构体 + buildList + printList'; body = @(Section 'linked_list_acm.cpp' '// ===== 力扣给的结构体' '// ===== 力扣上写的 Solution') }
    'TreeNode helpers' = [ordered]@{ prefix = 'treenode'; description = 'TreeNode 结构体 + 层序构造/打印（支持力扣 [1,null,2] 格式）'; body = @(Section 'binary_tree_acm.cpp' '// ===== 力扣给的结构体' '// ===== 力扣上写的 Solution') }
    'Read vector' = [ordered]@{ prefix = 'readvec'; description = '读入 n 和 n 个数'; body = @('int n;', 'cin >> n;', 'vector<${1:int}> ${2:a}(n);', 'for (int i = 0; i < n; i++) cin >> ${2:a}[i];', '$0') }
}

$json = $snippets | ConvertTo-Json -Depth 5
$out = Join-Path $root '.vscode\cpp.code-snippets'
[System.IO.File]::WriteAllText($out, $json, (New-Object System.Text.UTF8Encoding $false))
Write-Host "Wrote $out"
