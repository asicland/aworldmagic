#!/usr/bin/env python3
"""Generate build/vs2026/OpenSource/QXlsx/QXlsx/QXlsx.vcxproj"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
ITEMS = (ROOT / "build" / "vs2026" / "_bootstrap" / "qxlsx_items.xml").read_text(encoding="utf-8-sig")
OUT = ROOT / "build" / "vs2026" / "OpenSource" / "QXlsx" / "QXlsx" / "QXlsx.vcxproj"
OUT.parent.mkdir(parents=True, exist_ok=True)

VCXPROJ = f'''<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" ToolsVersion="17.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|x64">
      <Configuration>Debug</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|x64">
      <Configuration>Release</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
  </ItemGroup>
  <PropertyGroup Label="Globals">
    <ProjectGuid>{{E7F8A9B0-C1D2-4567-8901-ABCDEF123456}}</ProjectGuid>
    <Keyword>QtVS_v304</Keyword>
    <RootNamespace>QXlsx</RootNamespace>
    <ImportDirectoryBuildProps>false</ImportDirectoryBuildProps>
    <WindowsTargetPlatformVersion Condition="'$(Configuration)|$(Platform)' == 'Debug|x64'">10.0</WindowsTargetPlatformVersion>
    <WindowsTargetPlatformVersion Condition="'$(Configuration)|$(Platform)' == 'Release|x64'">10.0</WindowsTargetPlatformVersion>
    <QtMsBuild Condition="'$(QtMsBuild)'=='' OR !Exists('$(QtMsBuild)\\qt.targets')">$(MSBuildProjectDirectory)\\QtMsBuild</QtMsBuild>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.Default.props" />
  <PropertyGroup Condition="'$(Configuration)|$(Platform)' == 'Debug|x64'" Label="Configuration">
    <ConfigurationType>DynamicLibrary</ConfigurationType>
    <PlatformToolset>v145</PlatformToolset>
    <UseDebugLibraries>true</UseDebugLibraries>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)' == 'Release|x64'" Label="Configuration">
    <ConfigurationType>DynamicLibrary</ConfigurationType>
    <PlatformToolset>v145</PlatformToolset>
    <UseDebugLibraries>false</UseDebugLibraries>
    <WholeProgramOptimization>true</WholeProgramOptimization>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.props" />
  <ImportGroup Condition="Exists('$(QtMsBuild)\\qt_defaults.props')">
    <Import Project="$(QtMsBuild)\\qt_defaults.props" />
  </ImportGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)' == 'Debug|x64'" Label="QtSettings">
    <QtInstall>6.9.3_debug</QtInstall>
    <QtModules>core;core-private;gui;gui-private</QtModules>
    <QtBuildConfig>debug</QtBuildConfig>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)' == 'Release|x64'" Label="QtSettings">
    <QtInstall>6.9.3_release</QtInstall>
    <QtModules>core;core-private;gui;gui-private</QtModules>
    <QtBuildConfig>release</QtBuildConfig>
  </PropertyGroup>
  <Target Name="QtMsBuildNotFound" BeforeTargets="CustomBuild;ClCompile" Condition="!Exists('$(QtMsBuild)\\qt.targets') or !Exists('$(QtMsBuild)\\qt.props')">
    <Message Importance="High" Text="QtMsBuild: could not locate qt.targets, qt.props; project may not build correctly." />
  </Target>
  <ImportGroup Label="ExtensionSettings" />
  <ImportGroup Label="Shared" />
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)' == 'Debug|x64'">
    <Import Project="$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
    <Import Project="$(QtMsBuild)\\Qt.props" />
    <Import Project="..\\..\\..\\ThirdParty\\QXlsxVersion.props" />
    <Import Project="..\\..\\..\\ThirdParty\\QXlsxCompile.props" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)' == 'Release|x64'">
    <Import Project="$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
    <Import Project="$(QtMsBuild)\\Qt.props" />
    <Import Project="..\\..\\..\\ThirdParty\\QXlsxVersion.props" />
    <Import Project="..\\..\\..\\ThirdParty\\QXlsxCompile.props" />
  </ImportGroup>
  <PropertyGroup Label="UserMacros" />
{ITEMS}
  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" />
  <ImportGroup Condition="Exists('$(QtMsBuild)\\qt.targets')">
    <Import Project="$(QtMsBuild)\\qt.targets" />
  </ImportGroup>
  <ImportGroup Label="ExtensionTargets" />
</Project>
'''
OUT.write_text(VCXPROJ, encoding="utf-8", newline="\r\n")
print(f"Wrote {OUT}")
