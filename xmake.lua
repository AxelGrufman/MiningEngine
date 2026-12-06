set_project("MiningEngine")
set_version("0.1.0")
set_languages("c++20")

set_allowedarchs("x64")

add_rules("mode.debug", "mode.release")

-- Dependencies
add_requires("glfw 3.4")
add_requires("glad 2.0.8", {configs = {gl_version = "3.3", gl_profile = "core"}})
add_requires("glm")
add_requires("tinyobjloader v2.0.0rc13")
add_requires("stb")
add_requires("flecs 4.1.6")
add_requires("imgui v1.92.6-docking", {configs = {glfw = true, opengl3 = true}})

-- Engine Core
target("MiningEngine.Core")
set_kind("static")

add_files("src/Core/**.cpp")
add_headerfiles("src/Core/**.h", {install = false})
add_headerfiles("src/Core/**.hpp", {install = false})

add_packages("glfw", "glad", "glm", "tinyobjloader", "stb", "flecs",{public = true})

add_links("opengl32", {public = true})
add_includedirs("src/Core", {public = true})

-- Automatically discover the .NET 10 hosting pack
on_load(function (target)
	local output = os.iorunv("dotnet", {"--list-sdks"})

	local hostPath = nil
	local latestPatch = -1

	for sdkDir in output:gmatch("10%.[%d%.]+%s+%[([^%]]+)%]"
	) do
		local dotnetRoot = path.directory(sdkDir)
		local packRoot = path.join(dotnetRoot,"packs","Microsoft.NETCore.App.Host.win-x64")

		for _, pack in ipairs(os.dirs(path.join(packRoot, "10.*"))
		) do
			local patch = tonumber(path.filename(pack):match("^10%.0%.(%d+)$"))
			local nativePath = path.join(pack,"runtimes","win-x64","native")

			if patch
			and patch > latestPatch
			and os.isfile(path.join(nativePath, "nethost.h"))
			and os.isfile(path.join(nativePath, "hostfxr.h"))
			and os.isfile(path.join(nativePath, "coreclr_delegates.h"))
			and os.isfile(path.join(nativePath, "nethost.lib"))
			and os.isfile(path.join(nativePath, "nethost.dll"))
			then
				latestPatch = patch
				hostPath = nativePath
			end
		end
	end

	assert(hostPath, "Could not locate the .NET 10 x64 hosting pack!")

	print("[.NET] Hosting pack: " .. hostPath)

	target:add("includedirs", hostPath)
	target:add("linkdirs", hostPath, {public = true})
	target:add("links", "nethost", {public = true})
	
	target:data_set("dotnetHostPath", hostPath) 
end)

target_end()

-- Native Game 
target("MiningGame")
set_kind("static")

add_files("src/Game/**.cpp")
add_headerfiles("src/Game/**.h", {install = false})
add_headerfiles("src/Game/**.hpp", {install = false})

add_deps("MiningEngine.Core")
add_includedirs("src/Game", {public = true})

target_end()

-- Editor
target("MiningEngine.Editor")
set_kind("binary")

add_files("src/Editor/**.cpp")
add_headerfiles("src/Editor/**.h", {install = false})
add_headerfiles("src/Editor/**.hpp", {install = false})

add_deps("MiningEngine.Core", "MiningGame")
add_packages("imgui")

add_extrafiles("EngineAssets/**")
add_extrafiles("GameAssets/**")
set_rundir("$(projectdir)")

-- Build and deploy managed assemblies
before_build(function (target)
	import("core.project.config")

	local configuration = config.mode() == "debug" and "Debug" or "Release"
	local root = os.projectdir()
	local outputDir = path.absolute(target:targetdir(), root)
	local scriptCoreDir = path.join(outputDir, "Managed", "ScriptCore")
	local gameDir = path.join(outputDir, "Managed", "Game")

	os.mkdir(scriptCoreDir)
	os.mkdir(gameDir)

	-- Build ScriptCore
	print("[.NET] Building ScriptCore...")
	os.vrunv("dotnet", {"build",path.join(root,"src/ScriptCore/MiningEngine.ScriptCore.csproj"),"--configuration", configuration,"--output", scriptCoreDir})

	-- Build managed game
	print("[.NET] Building MiningGame...")
	os.vrunv("dotnet", {"build", path.join(root, "src/MiningGame.Managed/MiningGame.csproj"), "--configuration", configuration, "--output", gameDir})

	-- Deploy nethost.dll
	local core = target:dep("MiningEngine.Core")
	local hostPath = core:data("dotnetHostPath")
	os.cp(path.join(hostPath, "nethost.dll"), outputDir)
end)

target_end()


-- Generate mixed C++ and C# Rider solution
task("ide")
set_category("plugin")

on_run(function ()
	local root = os.projectdir()
	local outputDir = path.join(root, "ide")

	-- Generate native projects
	os.vrunv(os.programfile(), {"project", "-k", "vsxmake", "-m", "debug,release", "-a", "x64", outputDir})

	-- Locate generated solution
	local solutions = os.files( path.join(outputDir, "**.sln"))
	assert(#solutions == 1, "Expected exactly one generated solution!")
	local solution = solutions[1]

	-- Add existing managed projects
	os.vrunv("dotnet", {"sln", solution, "add", "--solution-folder", "Managed",
		path.join(root, "src/ScriptCore/MiningEngine.ScriptCore.csproj"),
		path.join(root, "src/MiningGame.Managed/MiningGame.csproj")
	})

	print("Mixed C++ and C# solution generated:")
	print(solution)
end)

set_menu {usage = "xmake ide", description = "Generate the mixed C++ and C# Rider solution", options = {}}
