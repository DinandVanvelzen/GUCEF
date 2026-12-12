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

#ifndef GUCEF_PROJECTGEN_CANDROIDSETTINGS_H
#define GUCEF_PROJECTGEN_CANDROIDSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/


#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Android related settings of a module, the contents of the <Android> element of a ModuleInfo.xml:
 *
 *    <Android>
 *      <App ApplicationId="com.example.app" Label="Example" Activity="com.vanvelzensoftware.gucef.GucefActivity"
 *           VersionCode="1" VersionName="0.1.0" MinSdk="26" Orientation="sensorLandscape" Assets="config" />
 *      <JavaSources Path="java" />
 *      <MavenDependency Coordinate="androidx.games:games-activity:$gamesActivityVersion$" />
 *      <Permission Name="android.permission.INTERNET" />
 *      <Permission Name="android.permission.ACCESS_LOCAL_NETWORK" Runtime="true" />
 *    </Android>
 *
 *  A module with an <App> element is an Android application: the androidgradle generator writes the Gradle project
 *  of it. The other elements can be set on any module: the generator collects them over the dependency closure
 *  of the application module.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CAndroidSettings : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::set< CORE::CString >             TStringSet;
    typedef GUCEF::map< CORE::CString, bool >       TPermissionMap;   // permission name -> whether it is requested at run time

    static const CORE::CString ClassTypeName;
    static const CORE::CString DefaultActivityClass;

    bool hasApp;                         // whether the module is an Android application
    CORE::CString applicationId;         // package name of the application
    CORE::CString label;                 // name shown to the user
    CORE::CString activityClass;         // fully qualified name of the activity class
    CORE::CString versionCode;           // integer as text, empty means 1
    CORE::CString versionName;           // empty means the SemVer of the module
    CORE::CString minSdk;                // empty means the minSdk of the versions file
    CORE::CString screenOrientation;     // value of android:screenOrientation, empty means unspecified
    CORE::CString appAssetsDir;          // directory relative to the module root with the files that go in the assets 'bin' directory

    TStringSet javaSourceDirs;           // java source directories, relative to the module root
    TStringSet mavenDependencies;        // maven coordinates, group:artifact:version
    TPermissionMap permissions;          // permissions the manifest requests

    CAndroidSettings( void );

    CAndroidSettings( const CAndroidSettings& src );

    virtual ~CAndroidSettings() GUCEF_VIRTUAL_OVERRIDE;

    CAndroidSettings& operator=( const CAndroidSettings& src );

    /**
     *  True when any Android setting is present
     */
    bool HasAnyAndroidSettings( void ) const;

    void Clear( void );

    /**
     *  Sets are united, a run time permission stays a run time permission,
     *  scalars of the merged in settings only fill what is empty unless onConflictOriginalInfoStays is false
     */
    bool Merge( const CAndroidSettings& settingsToMergeIn ,
                bool onConflictOriginalInfoStays = true   );

    /**
     *  Writes an <Android> child under the given node
     */
    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the <Android> child of the given node, if there is one
     */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CANDROIDSETTINGS_H ? */
