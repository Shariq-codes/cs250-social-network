# Windows build script (g++ from MSYS2 / MinGW).
#   ./build.ps1          build the program
#   ./build.ps1 test     build and run all tests
#   ./build.ps1 test graph   run one component's tests
#   ./build.ps1 bench    build and run the timing comparison
#   ./build.ps1 run      build and start the program
param(
    [ValidateSet('app', 'test', 'bench', 'run')][string]$Target = 'app',
    [string]$Suite = ''   # for test: list, hash, graph, ranking, relation, loader, network, edge, integration
)

Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force build | Out-Null

$lib = Get-ChildItem src/*.cpp | Where-Object Name -ne 'main.cpp' | ForEach-Object { "src/$($_.Name)" }
$tests = Get-ChildItem tests/*.cpp | ForEach-Object { "tests/$($_.Name)" }
$flags = '-std=c++17', '-Wall', '-Wextra', '-pedantic', '-Iinclude', '-static'
# MinGW has no sanitizer runtime; trap mode still stops on undefined behaviour.
$ubsan = '-g', '-fsanitize=undefined', '-fsanitize-undefined-trap-on-error'

switch ($Target) {
    'test'  { g++ @flags @ubsan $lib $tests -o build/tests.exe; if ($LASTEXITCODE -eq 0) { ./build/tests.exe $Suite } }
    'bench' { g++ @flags -O2 $lib bench/benchmark.cpp -o build/bench.exe; if ($LASTEXITCODE -eq 0) { ./build/bench.exe } }
    default {
        g++ @flags @ubsan $lib src/main.cpp -o build/network.exe
        if ($LASTEXITCODE -eq 0 -and $Target -eq 'run') { ./build/network.exe }
    }
}
exit $LASTEXITCODE
