$files_c = $(gci ./src/ -r -file -filter "*.c")
$files_h = $(gci ./src/ -r -file -filter "*.h" | foreach {"-I"+$_.Directory} | get-unique)

$build_dir = "./build/"
$bin_dir = "./build/bin/"
$bin_name = "mkimg.exe"
$files_o = @()

for ($i = 0; $i -lt $files_c.Count; $i++){
	$src = $files_c[$i]
	clang `
		$files_h `
		"-std=c23" `
		"-IC:/msys64/ucrt64/include" `
		-c $src.FullName `
		-o "$build_dir$($src.Name).o"
	
	$files_o += "$build_dir$($src.Name).o"
}

clang `
	$files_h `
	"-std=c23" `
	"-IC:/msys64/ucrt64/include" `
	$files_o `
	-o "$bin_dir$bin_name"

