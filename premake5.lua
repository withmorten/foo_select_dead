DebugDir = path.translate("C:\\Users\\morten\\Documents\\foobar2000")
DebugExe = "foobar2000.exe"
DebugArgs = ""

function addcopypath (bindir)
	postbuildcommands { '{COPYFILE} "%{cfg.buildtarget.abspath}" "' .. path.translate(bindir) .. "/" .. '%{cfg.buildtarget.name}"' }
	postbuildcommands { '{COPYFILE} "%{cfg.buildtarget.directory}/%{cfg.buildtarget.basename}.pdb" "' .. path.translate(bindir) .. "/" .. '%{cfg.buildtarget.basename}.pdb"' }
end

function setdebugpath (bindir, exename, args)
	debugdir (bindir)
	debugcommand (bindir .. "/" .. exename)
	debugargs (args)
end

workspace "foo_select_dead"
	configurations { "Release", "Debug" }
	platforms { "x64" }

	location "build"
	targetdir "bin/%{cfg.buildcfg}"

	startproject "foo_select_dead"

	characterset ("MBCS")
	staticruntime "off"
	links { "legacy_stdio_definitions" }
	defines { "_WINDLL", "_CRT_SECURE_NO_WARNINGS", "_CRT_NONSTDC_NO_DEPRECATE", "NOMINMAX" }
	cppdialect "C++17"

	filter "configurations:Debug"
		defines { "DEBUG" }
		symbols "full"
		optimize "off"
		runtime "debug"

	filter "configurations:Release"
		defines { "NDEBUG" }
		symbols "on"
		optimize "speed"
		runtime "release"
		linktimeoptimization "on"

project "foo_select_dead"
	kind "SharedLib"
	targetname "foo_select_dead"

	addcopypath (DebugDir)
	setdebugpath (DebugDir, DebugExe, DebugArgs)

	files { "src/dllmain.cpp" }
	files { "src/foo_select_dead.cpp" }
	files { "src/foo_select_dead.h" }

	files { "src/util.cpp" }
	files { "src/util.h" }

	includedirs { "vendor/ModUtils" }

	files { "vendor/ModUtils/MemoryMgr.h" }
	files { "vendor/ModUtils/Trampoline.h" }
	files { "vendor/ModUtils/Patterns.cpp" }
	files { "vendor/ModUtils/Patterns.h" }

	includedirs { "vendor/foobar2000_SDK/foobar2000" }
	includedirs { "vendor/foobar2000_SDK" }
	includedirs { "vendor/wtl/lib/native/include" }

	dependson { "foobar2000_SDK" }
	links { "foobar2000_sdk_helpers", "libPPUI", "pfc", "shared-x64" }

	libdirs { "vendor/foobar2000_SDK/foobar2000/shared" }

externalproject "foobar2000_SDK"
	location "vendor/foobar2000_SDK/foobar2000/SDK"
	uuid "E8091321-D79D-4575-86EF-064EA1A4A20D"
	kind "StaticLib"
	dependson { "foobar2000_sdk_helpers", "libPPUI", "pfc" }

externalproject "foobar2000_sdk_helpers"
	location "vendor/foobar2000_SDK/foobar2000/helpers"
	uuid "EE47764E-A202-4F85-A767-ABDAB4AFF35F"
	kind "StaticLib"

externalproject "libPPUI"
	location "vendor/foobar2000_SDK/libPPUI"
	uuid "7729EB82-4069-4414-964B-AD399091A03F"
	kind "StaticLib"

externalproject "pfc"
	location "vendor/foobar2000_SDK/pfc"
	uuid "EBFFFB4E-261D-44D3-B89C-957B31A0BF9C"
	kind "StaticLib"

-- externalproject "shared"
	-- location "vendor/foobar2000_SDK/foobar2000/shared"
	-- uuid "054C606B-17BF-4540-AC4E-A9A7243628B8"
	-- kind "StaticLib"
