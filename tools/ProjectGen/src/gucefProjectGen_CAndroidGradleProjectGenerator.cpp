/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#ifndef GUCEF_PROJECTGEN_ANDROIDGRADLEUTILS_H
#include "gucefProjectGen_AndroidGradleUtils.h"
#define GUCEF_PROJECTGEN_ANDROIDGRADLEUTILS_H
#endif /* GUCEF_PROJECTGEN_ANDROIDGRADLEUTILS_H ? */

#ifndef GUCEF_PROJECTGEN_CGRADLEPATHS_H
#include "gucefProjectGen_CGradlePaths.h"
#define GUCEF_PROJECTGEN_CGRADLEPATHS_H
#endif /* GUCEF_PROJECTGEN_CGRADLEPATHS_H ? */

#ifndef GUCEF_PROJECTGEN_SAPPCLOSURE_H
#include "gucefProjectGen_SAppClosure.h"
#define GUCEF_PROJECTGEN_SAPPCLOSURE_H
#endif /* GUCEF_PROJECTGEN_SAPPCLOSURE_H ? */

#include "gucefProjectGen_CAndroidGradleProjectGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, CORE::CString >           TStringStringMap;
typedef GUCEF::map< CORE::CString, CModuleInfoEntryPtr >     TNameToEntryMap;

/*-------------------------------------------------------------------------*/

/**
 *  Reads a properties file: key=value per line, lines starting with # and empty lines are skipped
 */
static bool
LoadVersions( const CORE::CString& filePath ,
              TStringStringMap& values      )
{GUCEF_TRACE;

    CORE::CString content;
    if ( !CORE::LoadTextFileAsString( filePath, content, true, "\n" ) )
        return false;

    TStringVector lines = content.ParseElements( '\n', false );
    TStringVector::const_iterator i = lines.begin();
    while ( i != lines.end() )
    {
        CORE::CString line = (*i).Trim( true ).Trim( false );
        if ( !line.IsNULLOrEmpty() && line[ 0 ] != '#' )
        {
            Int32 eq = line.HasChar( '=' );
            if ( eq > 0 )
            {
                CORE::CString key = line.SubstrToIndex( (UInt32) eq, true ).Trim( true ).Trim( false );
                CORE::CString value = line.CutChars( (UInt32) eq + 1, true ).Trim( true ).Trim( false );
                values[ key ] = value;
            }
        }
        ++i;
    }
    return !values.empty();
}

/*-------------------------------------------------------------------------*/

/**
 *  Replaces each $key$ with the value of that key of the versions file. False if a placeholder remains.
 */
static bool
ResolveVersionPlaceholders( CORE::CString& text            ,
                            const TStringStringMap& values )
{GUCEF_TRACE;

    TStringStringMap::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        text = text.ReplaceSubstr( "$" + (*i).first + "$", (*i).second );
        ++i;
    }
    return text.HasChar( '$' ) < 0;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetValue( const TStringStringMap& values, const char* key, const char* defaultValue = "" )
{GUCEF_TRACE;

    TStringStringMap::const_iterator i = values.find( key );
    return i == values.end() ? CORE::CString( defaultValue ) : (*i).second;
}

/*-------------------------------------------------------------------------*/

/**
 *  The module info of the module for Android: the 'all' definition with the android one merged over it
 */
static CModuleInfoPtr
FlattenForAndroid( const CModuleInfoEntryPtr& entry )
{GUCEF_TRACE;

    const CModuleInfoPtr allInfo = entry->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms );
    const CModuleInfoPtr androidInfo = entry->FindModuleInfoForPlatform( KnownPlatforms::Android64 );

    if ( !allInfo.IsNULL() && !androidInfo.IsNULL() )
    {
        CModuleInfoPtr merged = CModuleInfo::CreateSharedObjWithParam( *allInfo );
        merged->Merge( androidInfo );
        return merged;
    }
    if ( !allInfo.IsNULL() )
        return CModuleInfo::CreateSharedObjWithParam( *allInfo );
    if ( !androidInfo.IsNULL() )
        return CModuleInfo::CreateSharedObjWithParam( *androidInfo );
    return CModuleInfoPtr();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
CollectClosure( const CProjectInfo& projectInfo        ,
                const CModuleInfoEntryPtr& appEntry    ,
                const TStringStringMap& versions       ,
                SAppClosure& closure                   )
{GUCEF_TRACE;

    TModuleInfoEntryPtrSet dependencies;
    projectInfo.GetModuleDependencies( appEntry, KnownPlatforms::Android64, dependencies, true, true, false );
    dependencies.insert( appEntry );

    // A binary package is a logical dependency of the modules that use it: what it adds to the app, such as the Maven
    // coordinate of the package that a feed serves, is part of the app all the same. The dependency chains only follow the
    // logical dependencies of a module through other logical dependencies, so each module of the closure is asked
    TModuleInfoEntryPtrSet binaryPackages;
    TModuleInfoEntryPtrSet::const_iterator c = dependencies.begin();
    while ( c != dependencies.end() )
    {
        TModuleInfoEntryPtrSet logicalDependencies;
        projectInfo.GetModuleDependencies( (*c), KnownPlatforms::Android64, logicalDependencies, false, false, true );
        TModuleInfoEntryPtrSet::const_iterator l = logicalDependencies.begin();
        while ( l != logicalDependencies.end() )
        {
            if ( (*l)->HasAnyModuleInfoWithModuleType( MODULETYPE_BINARY_PACKAGE ) )
                binaryPackages.insert( (*l) );
            ++l;
        }
        ++c;
    }
    dependencies.insert( binaryPackages.begin(), binaryPackages.end() );

    // Order by name so the generated files do not depend on pointer values
    TNameToEntryMap ordered;
    TModuleInfoEntryPtrSet::const_iterator d = dependencies.begin();
    while ( d != dependencies.end() )
    {
        ordered[ (*d)->GetConsensusName() ] = (*d);
        ++d;
    }

    GUCEF::map< CORE::CString, CORE::CString > versionOfArtifact;     // group:artifact -> version
    bool success = true;

    TNameToEntryMap::const_iterator i = ordered.begin();
    while ( i != ordered.end() )
    {
        const CORE::CString& moduleName = (*i).first;
        const CModuleInfoEntryPtr& entry = (*i).second;
        CModuleInfoPtr info = FlattenForAndroid( entry );
        const CORE::CString& rootDir = entry->GetAbsolutePathToModuleRootDir();

        if ( !info.IsNULL() )
        {
            const CAndroidSettings& settings = info->androidSettings;

            CAndroidSettings::TStringSet::const_iterator j = settings.javaSourceDirs.begin();
            while ( j != settings.javaSourceDirs.end() )
            {
                closure.javaSourceDirs.push_back( CORE::CombinePath( rootDir, (*j) ) );
                ++j;
            }

            j = settings.mavenDependencies.begin();
            while ( j != settings.mavenDependencies.end() )
            {
                CORE::CString coordinate = (*j);
                if ( !ResolveVersionPlaceholders( coordinate, versions ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AndroidGradle: module " + moduleName + " has maven dependency \"" + (*j) +
                        "\" with a placeholder which has no value in the versions file" );
                    success = false;
                }
                else
                {
                    // group:artifact:version, the same group:artifact must not appear with two versions
                    Int32 lastColon = coordinate.HasChar( ':', false );
                    if ( lastColon > 0 )
                    {
                        CORE::CString artifact = coordinate.SubstrToIndex( (UInt32) lastColon, true );
                        CORE::CString version = coordinate.CutChars( (UInt32) lastColon + 1, true );
                        GUCEF::map< CORE::CString, CORE::CString >::const_iterator v = versionOfArtifact.find( artifact );
                        if ( v != versionOfArtifact.end() && (*v).second != version )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AndroidGradle: maven dependency " + artifact + " is used with versions " +
                                (*v).second + " and " + version + ", module " + moduleName + " must use the same version as the other modules" );
                            success = false;
                        }
                        versionOfArtifact[ artifact ] = version;
                    }
                    closure.mavenCoordinates.insert( coordinate );
                }
                ++j;
            }

            CAndroidSettings::TPermissionMap::const_iterator p = settings.permissions.begin();
            while ( p != settings.permissions.end() )
            {
                GUCEF::map< CORE::CString, bool >::iterator existing = closure.permissions.find( (*p).first );
                if ( existing == closure.permissions.end() )
                    closure.permissions[ (*p).first ] = (*p).second;
                else
                    (*existing).second = (*existing).second || (*p).second;
                ++p;
            }
        }

        CORE::CString dataDir = CORE::CombinePath( rootDir, "data" );
        if ( CORE::DirExists( dataDir ) )
            closure.dataDirs[ moduleName ] = dataDir;

        ++i;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateSettingsFile( const CORE::CString& targetName )
{GUCEF_TRACE;

    CORE::CString content;
    content += "// Generated by ProjectGenerator (androidgradle). Do not edit: change the ModuleInfo.xml files and regenerate.\n";
    content += "pluginManagement {\n";
    content += "    repositories {\n";
    content += "        google()\n";
    content += "        mavenCentral()\n";
    content += "        gradlePluginPortal()\n";
    content += "    }\n";
    content += "}\n";
    content += "dependencyResolutionManagement {\n";
    content += "    repositories {\n";
    content += "        google()\n";
    content += "        mavenCentral()\n";
    content += "    }\n";
    content += "}\n";
    content += "rootProject.name = \"" + KotlinEscape( targetName ) + "\"\n";
    return content;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateGradleProperties( void )
{GUCEF_TRACE;

    CORE::CString content;
    content += "# Generated by ProjectGenerator (androidgradle). Do not edit: change the ModuleInfo.xml files and regenerate.\n";
    content += "android.useAndroidX=true\n";
    content += "org.gradle.jvmargs=-Xmx4g\n";
    content += "org.gradle.caching=true\n";
    return content;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateManifest( const CAndroidSettings& app            ,
                  const SAppClosure& closure             ,
                  const CORE::CString& moduleName       ,
                  const CORE::CString& label            ,
                  const CORE::CString& activityClass    )
{GUCEF_TRACE;

    CORE::CString runtimePermissions;
    CORE::CString content;
    content += "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n";
    content += "<!-- Generated by ProjectGenerator (androidgradle). Do not edit: change the ModuleInfo.xml files and regenerate. -->\n";
    content += "<manifest xmlns:android=\"http://schemas.android.com/apk/res/android\">\n";

    GUCEF::map< CORE::CString, bool >::const_iterator p = closure.permissions.begin();
    while ( p != closure.permissions.end() )
    {
        content += "    <uses-permission android:name=\"" + XmlEscape( (*p).first ) + "\" />\n";
        if ( (*p).second )
        {
            if ( !runtimePermissions.IsNULLOrEmpty() )
                runtimePermissions += ",";
            runtimePermissions += (*p).first;
        }
        ++p;
    }

    content += "    <uses-feature android:glEsVersion=\"0x00030000\" android:required=\"true\" />\n";
    content += "    <application android:label=\"" + XmlEscape( label ) + "\"\n";
    content += "                 android:hasCode=\"true\"\n";
    content += "                 android:allowBackup=\"false\"\n";
    content += "                 android:theme=\"@style/Theme.AppCompat.NoActionBar\">\n";
    content += "        <activity android:name=\"" + XmlEscape( activityClass ) + "\"\n";
    content += "                  android:exported=\"true\"\n";
    content += "                  android:launchMode=\"singleTask\"\n";
    if ( !app.screenOrientation.IsNULLOrEmpty() )
        content += "                  android:screenOrientation=\"" + XmlEscape( app.screenOrientation ) + "\"\n";
    content += "                  android:windowSoftInputMode=\"adjustResize\"\n";
    content += "                  android:configChanges=\"orientation|screenSize|screenLayout|smallestScreenSize|keyboard|keyboardHidden|navigation|density|uiMode|locale|layoutDirection|fontScale\">\n";
    content += "            <meta-data android:name=\"android.app.lib_name\" android:value=\"gucefANDROIDGLUE\" />\n";
    content += "            <meta-data android:name=\"gucef.app_lib\" android:value=\"" + XmlEscape( moduleName ) + "\" />\n";
    content += "            <meta-data android:name=\"gucef.runtime_permissions\" android:value=\"" + XmlEscape( runtimePermissions ) + "\" />\n";
    content += "            <intent-filter>\n";
    content += "                <action android:name=\"android.intent.action.MAIN\" />\n";
    content += "                <category android:name=\"android.intent.category.LAUNCHER\" />\n";
    content += "            </intent-filter>\n";
    content += "        </activity>\n";
    content += "    </application>\n";
    content += "</manifest>\n";
    return content;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateBuildScript( const CProjectInfo& projectInfo        ,
                     const CAndroidSettings& app            ,
                     const SAppClosure& closure             ,
                     const TStringStringMap& versions       ,
                     const CORE::CString& targetName        ,
                     const CORE::CString& applicationId     ,
                     const CORE::CString& versionName       ,
                     const CORE::CString& gradleDir         ,
                     const CORE::CString& buildDir          ,
                     const CORE::CString& projectRootDir    ,
                     const CORE::CString& appRootDir        )
{GUCEF_TRACE;

    CGradlePaths paths( projectInfo, gradleDir );

    // The expressions first: they decide which root variables the script needs
    CORE::CString javaDirs;
    GUCEF::set< CORE::CString > seenJavaDirs;
    GUCEF::vector< CORE::CString >::const_iterator j = closure.javaSourceDirs.begin();
    while ( j != closure.javaSourceDirs.end() )
    {
        CORE::CString expr = paths.Expr( (*j) );
        if ( seenJavaDirs.insert( expr ).second )
        {
            if ( !javaDirs.IsNULLOrEmpty() ) javaDirs += ", ";
            javaDirs += "\"" + expr + "\"";
        }
        ++j;
    }

    CORE::CString stageCopies;
    if ( !app.appAssetsDir.IsNULLOrEmpty() )
    {
        stageCopies += "    from(\"" + paths.Expr( CORE::CombinePath( appRootDir, app.appAssetsDir ) ) + "\") { into(\"bin\") }\n";
    }
    GUCEF::map< CORE::CString, CORE::CString >::const_iterator dd = closure.dataDirs.begin();
    while ( dd != closure.dataDirs.end() )
    {
        stageCopies += "    from(\"" + paths.Expr( (*dd).second ) + "\") { into(\"data/" + KotlinEscape( (*dd).first ) + "\") }\n";
        ++dd;
    }

    CORE::CString cmakeListsExpr = KotlinEscape( paths.RelativeToGradleDir( projectRootDir ) );
    CORE::CString buildDirExpr = KotlinEscape( paths.RelativeToGradleDir( CORE::CombinePath( buildDir, targetName ) ) );

    CORE::CString minSdk = app.minSdk.IsNULLOrEmpty() ? GetValue( versions, "minSdk", "26" ) : app.minSdk;
    CORE::CString versionCode = app.versionCode.IsNULLOrEmpty() ? CORE::CString( "1" ) : app.versionCode;

    CORE::CString content;
    content += "// Generated by ProjectGenerator (androidgradle). Do not edit: change the ModuleInfo.xml files and regenerate.\n";
    content += "plugins {\n";
    content += "    id(\"com.android.application\") version \"" + GetValue( versions, "agpVersion" ) + "\"\n";
    content += "}\n\n";

    // Roots of the projects this project depends on: the environment variable of the root or of the checkout, else the
    // location relative to this project
    content += "fun projectRoot(rootVariable: String, homeVariable: String, fallback: String): String =\n";
    content += "    System.getenv(rootVariable) ?: System.getenv(homeVariable) ?: projectDir.resolve(fallback).canonicalPath\n\n";
    content += "val ownRoot = projectDir.resolve(\"" + cmakeListsExpr + "\").canonicalPath\n";
    CGradlePaths::TRootMap::const_iterator r = paths.GetUsedRoots().begin();
    while ( r != paths.GetUsedRoots().end() )
    {
        const TDependencyProject* dependencyProject = (*r).second;
        content += "val " + dependencyProject->rootVariable + " = projectRoot(\"" + KotlinEscape( dependencyProject->rootVariable ) + "\", \"" +
            KotlinEscape( CProjectInfo::GetProjectHomeVariableName( dependencyProject->rootVariable ) ) + "\", \"" +
            KotlinEscape( paths.RelativeToGradleDir( dependencyProject->rootDir ) ) + "\")\n";
        ++r;
    }
    content += "\n";
    content += "layout.buildDirectory.set(projectDir.resolve(\"" + buildDirExpr + "/gradle\"))\n\n";

    // Release builds are signed with the key the environment names; without one they are signed with the debug key of
    // the SDK, which installs by side-loading but is not accepted by a store
    content += "val releaseKeystore: String? = System.getenv(\"GUCEF_ANDROID_KEYSTORE\")\n";
    content += "val hasReleaseKey = !releaseKeystore.isNullOrEmpty()\n\n";

    content += "android {\n";
    content += "    namespace = \"" + KotlinEscape( applicationId ) + "\"\n";
    content += "    compileSdk = " + GetValue( versions, "compileSdk" ) + "\n";
    content += "    ndkVersion = \"" + GetValue( versions, "ndkVersion" ) + "\"\n";
    content += "    defaultConfig {\n";
    content += "        applicationId = \"" + KotlinEscape( applicationId ) + "\"\n";
    content += "        minSdk = " + minSdk + "\n";
    content += "        targetSdk = " + GetValue( versions, "targetSdk" ) + "\n";
    content += "        versionCode = " + versionCode + "\n";
    content += "        versionName = \"" + KotlinEscape( versionName ) + "\"\n";
    content += "        ndk {\n";
    content += "            abiFilters += listOf(";
    TStringVector abis = GetValue( versions, "abis", "arm64-v8a" ).ParseElements( ',', false );
    for ( size_t a = 0; a < abis.size(); ++a )
    {
        if ( a > 0 ) content += ", ";
        content += "\"" + abis[ a ].Trim( true ).Trim( false ) + "\"";
    }
    content += ")\n";
    content += "        }\n";
    content += "        externalNativeBuild {\n";
    content += "            cmake {\n";
    content += "                arguments += listOf(\n";
    content += "                    \"-DGUCEF_BUILD_TARGET=" + KotlinEscape( targetName ) + "\",\n";
    content += "                    \"-DANDROID_STL=c++_shared\",\n";
    content += "                    \"-DBUILD_SHARED_LIBS=ON\",\n";
    content += "                    \"-DCMAKE_POLICY_VERSION_MINIMUM=3.5\"";
    if ( projectInfo.GetProjectName() == "GUCEF" )
        content += ",\n                    \"-DGUCEF_HOME=$ownRoot\"";
    r = paths.GetUsedRoots().begin();
    while ( r != paths.GetUsedRoots().end() )
    {
        const TDependencyProject* dependencyProject = (*r).second;
        content += ",\n                    \"-D" + dependencyProject->rootVariable + "=$" + dependencyProject->rootVariable + "\"";
        content += ",\n                    \"-D" + CProjectInfo::GetProjectHomeVariableName( dependencyProject->rootVariable ) + "=$" + dependencyProject->rootVariable + "\"";
        ++r;
    }
    content += "\n                )\n";
    content += "            }\n";
    content += "        }\n";
    content += "    }\n";
    content += "    externalNativeBuild {\n";
    content += "        cmake {\n";
    content += "            path = file(\"$ownRoot/CMakeLists.txt\")\n";
    content += "            version = \"" + GetValue( versions, "cmakeVersion" ) + "\"\n";
    content += "            buildStagingDirectory = projectDir.resolve(\"" + buildDirExpr + "/cxx\")\n";
    content += "        }\n";
    content += "    }\n";
    content += "    if (hasReleaseKey) {\n";
    content += "        signingConfigs {\n";
    content += "            create(\"gucefRelease\") {\n";
    content += "                storeFile = file(releaseKeystore!!)\n";
    content += "                storePassword = System.getenv(\"GUCEF_ANDROID_KEYSTORE_PASSWORD\")\n";
    content += "                keyAlias = System.getenv(\"GUCEF_ANDROID_KEY_ALIAS\")\n";
    content += "                keyPassword = System.getenv(\"GUCEF_ANDROID_KEY_PASSWORD\") ?: System.getenv(\"GUCEF_ANDROID_KEYSTORE_PASSWORD\")\n";
    content += "            }\n";
    content += "        }\n";
    content += "    }\n";
    // The three variants of the PC builds: debug (debuggable, CMake Debug), release (CMake Release, native libraries
    // stripped) and relWithDebInfo (as release, CMake RelWithDebInfo, native libraries keep their symbols)
    content += "    buildTypes {\n";
    content += "        getByName(\"release\") {\n";
    content += "            signingConfig = signingConfigs.getByName(if (hasReleaseKey) \"gucefRelease\" else \"debug\")\n";
    content += "            externalNativeBuild {\n";
    content += "                cmake {\n";
    content += "                    arguments += \"-DCMAKE_BUILD_TYPE=Release\"\n";
    content += "                }\n";
    content += "            }\n";
    content += "        }\n";
    content += "        create(\"relWithDebInfo\") {\n";
    content += "            isDebuggable = false\n";
    content += "            signingConfig = signingConfigs.getByName(if (hasReleaseKey) \"gucefRelease\" else \"debug\")\n";
    content += "            matchingFallbacks += \"release\"\n";
    content += "            externalNativeBuild {\n";
    content += "                cmake {\n";
    content += "                    arguments += \"-DCMAKE_BUILD_TYPE=RelWithDebInfo\"\n";
    content += "                }\n";
    content += "            }\n";
    content += "        }\n";
    content += "    }\n";
    content += "    packaging {\n";
    content += "        jniLibs {\n";
    content += "            useLegacyPackaging = true\n";
    content += "        }\n";
    content += "    }\n";
    content += "    sourceSets {\n";
    content += "        getByName(\"main\") {\n";
    if ( !javaDirs.IsNULLOrEmpty() )
        content += "            java.srcDirs(" + javaDirs + ")\n";
    content += "            assets.srcDir(layout.buildDirectory.dir(\"gucefAssets\").get().asFile)\n";
    content += "        }\n";
    content += "    }\n";
    content += "}\n\n";

    content += "androidComponents {\n";
    content += "    onVariants(selector().withBuildType(\"relWithDebInfo\")) { variant ->\n";
    content += "        variant.packaging.jniLibs.keepDebugSymbols.add(\"**/*.so\")\n";
    content += "    }\n";
    content += "}\n\n";

    content += "dependencies {\n";
    GUCEF::set< CORE::CString >::const_iterator m = closure.mavenCoordinates.begin();
    while ( m != closure.mavenCoordinates.end() )
    {
        content += "    implementation(\"" + KotlinEscape( (*m) ) + "\")\n";
        ++m;
    }
    content += "}\n\n";

    // The files the application finds at run time next to its libraries: its own configuration as 'bin' and the data
    // directory of each module as 'data/<module>'. The activity extracts them to the files directory of the application
    content += "val stageGucefAssets by tasks.registering(Sync::class) {\n";
    content += "    into(layout.buildDirectory.dir(\"gucefAssets\"))\n";
    content += stageCopies;
    content += "}\n";
    content += "// every task that reads the assets (merge, lint, packaging) runs after the staging\n";
    content += "tasks.configureEach {\n";
    content += "    if (name != \"stageGucefAssets\" && name != \"clean\") {\n";
    content += "        dependsOn(stageGucefAssets)\n";
    content += "    }\n";
    content += "}\n";
    return content;
}

/*-------------------------------------------------------------------------*/

CAndroidGradleProjectGenerator::CAndroidGradleProjectGenerator( void )
    : CIProjectGenerator()
    , m_capabilities()
{GUCEF_TRACE;

    m_capabilities.AddSupportedPlatform( "android" );
}

/*-------------------------------------------------------------------------*/

CAndroidGradleProjectGenerator::~CAndroidGradleProjectGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAndroidGradleProjectGenerator::GetCapabilities( CProjectGeneratorCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities = m_capabilities;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAndroidGradleProjectGenerator::GenerateProject( const CProjectInfo& projectInfo      ,
                                                 const CORE::CString& outputDir       ,
                                                 bool addGeneratorCompileTimeToOutput ,
                                                 const CORE::CValueList& params       )
{GUCEF_TRACE;

    // Find the Android applications of this project
    TNameToEntryMap apps;
    TStringToModuleInfoEntryPtrMap::const_iterator m = projectInfo.modules.begin();
    while ( m != projectInfo.modules.end() )
    {
        const CModuleInfoEntryPtr& entry = (*m).second;
        if ( !entry->IsExternalModule() )
        {
            CModuleInfoPtr info = FlattenForAndroid( entry );
            if ( !info.IsNULL() && info->androidSettings.hasApp )
                apps[ entry->GetConsensusName() ] = entry;
        }
        ++m;
    }
    if ( apps.empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AndroidGradle: the project has no Android applications, no Gradle projects are generated" );
        return true;
    }

    CORE::CString versionsFile = params.GetValueAlways( "androidgradlegen:VersionsFile" ).AsString( CORE::CString::Empty, true );
    if ( versionsFile.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AndroidGradle: the parameter androidgradlegen:VersionsFile is needed to generate the Gradle projects of the Android applications" );
        return false;
    }
    versionsFile = CORE::RelativePath( versionsFile, true );
    TStringStringMap versions;
    if ( !LoadVersions( versionsFile, versions ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AndroidGradle: failed to load the versions file " + versionsFile );
        return false;
    }
    static const char* const neededKeys[] = { "agpVersion", "compileSdk", "targetSdk", "minSdk", "ndkVersion", "cmakeVersion" };
    for ( size_t k = 0; k < sizeof(neededKeys) / sizeof(neededKeys[0]); ++k )
    {
        if ( versions.find( neededKeys[ k ] ) == versions.end() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, CORE::CString( "AndroidGradle: the versions file " ) + versionsFile + " has no value for " + neededKeys[ k ] );
            return false;
        }
    }

    CORE::CString projectRootDir = CORE::RelativePath( outputDir, true );
    CORE::CString gradleOutputDir = params.GetValueAlways( "androidgradlegen:OutputDir" ).AsString( CORE::CString::Empty, true );
    gradleOutputDir = gradleOutputDir.IsNULLOrEmpty() ? CORE::CombinePath( projectRootDir, "projects/Android/gradle" ) : CORE::RelativePath( gradleOutputDir, true );
    CORE::CString buildDir = params.GetValueAlways( "androidgradlegen:BuildDir" ).AsString( CORE::CString::Empty, true );
    buildDir = buildDir.IsNULLOrEmpty() ? CORE::CombinePath( projectRootDir, "common/bin/android" ) : CORE::RelativePath( buildDir, true );

    bool totalSuccess = true;
    TNameToEntryMap::const_iterator a = apps.begin();
    while ( a != apps.end() )
    {
        const CORE::CString& moduleName = (*a).first;
        const CModuleInfoEntryPtr& entry = (*a).second;
        CModuleInfoPtr info = FlattenForAndroid( entry );
        const CAndroidSettings& app = info->androidSettings;

        CORE::CString targetName = projectInfo.GetProjectName() + "_exe_" + moduleName;
        CORE::CString gradleDir = CORE::CombinePath( gradleOutputDir, targetName );

        SAppClosure closure;
        if ( !CollectClosure( projectInfo, entry, versions, closure ) )
        {
            totalSuccess = false;
            ++a;
            continue;
        }

        // The application always needs the permissions its libraries need and the activity of the glue
        CORE::CString label = app.label.IsNULLOrEmpty() ? moduleName : app.label;
        CORE::CString activityClass = app.activityClass.IsNULLOrEmpty() ? CAndroidSettings::DefaultActivityClass : app.activityClass;
        CORE::CString versionName = app.versionName;
        if ( versionName.IsNULLOrEmpty() )
            versionName = info->metadata.HasSemVer() ? info->metadata.GetSemVer().ToString() : CORE::CString( "0.0.1" );

        if ( !CORE::CreateDirs( CORE::CombinePath( gradleDir, "src/main" ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AndroidGradle: failed to create the folder " + gradleDir );
            totalSuccess = false;
            ++a;
            continue;
        }

        CORE::CString buildScript = GenerateBuildScript( projectInfo, app, closure, versions, targetName, app.applicationId, versionName,
                                                         gradleDir, buildDir, projectRootDir, entry->GetAbsolutePathToModuleRootDir() );

        totalSuccess = CORE::WriteStringAsTextFile( CORE::CombinePath( gradleDir, "build.gradle.kts" ), buildScript, true, "\n", true ) && totalSuccess;
        totalSuccess = CORE::WriteStringAsTextFile( CORE::CombinePath( gradleDir, "settings.gradle.kts" ), GenerateSettingsFile( targetName ), true, "\n", true ) && totalSuccess;
        totalSuccess = CORE::WriteStringAsTextFile( CORE::CombinePath( gradleDir, "gradle.properties" ), GenerateGradleProperties(), true, "\n", true ) && totalSuccess;
        totalSuccess = CORE::WriteStringAsTextFile( CORE::CombinePath( gradleDir, "src/main/AndroidManifest.xml" ),
                                                    GenerateManifest( app, closure, moduleName, label, activityClass ), true, "\n", true ) && totalSuccess;
        totalSuccess = CORE::WriteStringAsTextFile( CORE::CombinePath( gradleDir, ".gitignore" ), "/.gradle/\n/local.properties\n", true, "\n", true ) && totalSuccess;

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AndroidGradle: generated the Gradle project of " + moduleName + " in " + gradleDir );
        ++a;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
