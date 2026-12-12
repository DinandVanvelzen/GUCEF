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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefProjectGen_CAndroidSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAndroidSettings::ClassTypeName = "GUCEF::PROJECTGEN::CAndroidSettings";
const CORE::CString CAndroidSettings::DefaultActivityClass = "com.vanvelzensoftware.gucef.GucefActivity";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAndroidSettings::CAndroidSettings( void )
    : CORE::CIDataNodeSerializable()
    , hasApp( false )
    , applicationId()
    , label()
    , activityClass()
    , versionCode()
    , versionName()
    , minSdk()
    , screenOrientation()
    , appAssetsDir()
    , javaSourceDirs()
    , mavenDependencies()
    , permissions()
{GUCEF_TRACE;

}

/*---------------------------------------------------------------------------*/

CAndroidSettings::CAndroidSettings( const CAndroidSettings& src )
    : CORE::CIDataNodeSerializable( src )
    , hasApp( src.hasApp )
    , applicationId( src.applicationId )
    , label( src.label )
    , activityClass( src.activityClass )
    , versionCode( src.versionCode )
    , versionName( src.versionName )
    , minSdk( src.minSdk )
    , screenOrientation( src.screenOrientation )
    , appAssetsDir( src.appAssetsDir )
    , javaSourceDirs( src.javaSourceDirs )
    , mavenDependencies( src.mavenDependencies )
    , permissions( src.permissions )
{GUCEF_TRACE;

}

/*---------------------------------------------------------------------------*/

CAndroidSettings::~CAndroidSettings()
{GUCEF_TRACE;

}

/*---------------------------------------------------------------------------*/

CAndroidSettings&
CAndroidSettings::operator=( const CAndroidSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        hasApp = src.hasApp;
        applicationId = src.applicationId;
        label = src.label;
        activityClass = src.activityClass;
        versionCode = src.versionCode;
        versionName = src.versionName;
        minSdk = src.minSdk;
        screenOrientation = src.screenOrientation;
        appAssetsDir = src.appAssetsDir;
        javaSourceDirs = src.javaSourceDirs;
        mavenDependencies = src.mavenDependencies;
        permissions = src.permissions;
    }
    return *this;
}

/*---------------------------------------------------------------------------*/

bool
CAndroidSettings::HasAnyAndroidSettings( void ) const
{GUCEF_TRACE;

    return hasApp || !javaSourceDirs.empty() || !mavenDependencies.empty() || !permissions.empty();
}

/*---------------------------------------------------------------------------*/

void
CAndroidSettings::Clear( void )
{GUCEF_TRACE;

    hasApp = false;
    applicationId.Clear();
    label.Clear();
    activityClass.Clear();
    versionCode.Clear();
    versionName.Clear();
    minSdk.Clear();
    screenOrientation.Clear();
    appAssetsDir.Clear();
    javaSourceDirs.clear();
    mavenDependencies.clear();
    permissions.clear();
}

/*---------------------------------------------------------------------------*/

static void
MergeScalar( CORE::CString& original, const CORE::CString& toMergeIn, bool onConflictOriginalInfoStays )
{GUCEF_TRACE;

    if ( original.IsNULLOrEmpty() )
        original = toMergeIn;
    else
    if ( !onConflictOriginalInfoStays && !toMergeIn.IsNULLOrEmpty() )
        original = toMergeIn;
}

/*---------------------------------------------------------------------------*/

bool
CAndroidSettings::Merge( const CAndroidSettings& settingsToMergeIn ,
                         bool onConflictOriginalInfoStays          )
{GUCEF_TRACE;

    hasApp = hasApp || settingsToMergeIn.hasApp;
    MergeScalar( applicationId, settingsToMergeIn.applicationId, onConflictOriginalInfoStays );
    MergeScalar( label, settingsToMergeIn.label, onConflictOriginalInfoStays );
    MergeScalar( activityClass, settingsToMergeIn.activityClass, onConflictOriginalInfoStays );
    MergeScalar( versionCode, settingsToMergeIn.versionCode, onConflictOriginalInfoStays );
    MergeScalar( versionName, settingsToMergeIn.versionName, onConflictOriginalInfoStays );
    MergeScalar( minSdk, settingsToMergeIn.minSdk, onConflictOriginalInfoStays );
    MergeScalar( screenOrientation, settingsToMergeIn.screenOrientation, onConflictOriginalInfoStays );
    MergeScalar( appAssetsDir, settingsToMergeIn.appAssetsDir, onConflictOriginalInfoStays );

    javaSourceDirs.insert( settingsToMergeIn.javaSourceDirs.begin(), settingsToMergeIn.javaSourceDirs.end() );
    mavenDependencies.insert( settingsToMergeIn.mavenDependencies.begin(), settingsToMergeIn.mavenDependencies.end() );

    TPermissionMap::const_iterator i = settingsToMergeIn.permissions.begin();
    while ( i != settingsToMergeIn.permissions.end() )
    {
        TPermissionMap::iterator existing = permissions.find( (*i).first );
        if ( existing == permissions.end() )
            permissions[ (*i).first ] = (*i).second;
        else
            (*existing).second = (*existing).second || (*i).second;
        ++i;
    }
    return true;
}

/*---------------------------------------------------------------------------*/

bool
CAndroidSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !HasAnyAndroidSettings() )
        return true;

    CORE::CDataNode androidNode;
    androidNode.SetName( "Android" );

    if ( hasApp )
    {
        CORE::CDataNode appNode;
        appNode.SetName( "App" );
        appNode.SetAttribute( "ApplicationId", applicationId );
        if ( !label.IsNULLOrEmpty() ) appNode.SetAttribute( "Label", label );
        if ( !activityClass.IsNULLOrEmpty() ) appNode.SetAttribute( "Activity", activityClass );
        if ( !versionCode.IsNULLOrEmpty() ) appNode.SetAttribute( "VersionCode", versionCode );
        if ( !versionName.IsNULLOrEmpty() ) appNode.SetAttribute( "VersionName", versionName );
        if ( !minSdk.IsNULLOrEmpty() ) appNode.SetAttribute( "MinSdk", minSdk );
        if ( !screenOrientation.IsNULLOrEmpty() ) appNode.SetAttribute( "Orientation", screenOrientation );
        if ( !appAssetsDir.IsNULLOrEmpty() ) appNode.SetAttribute( "Assets", appAssetsDir );
        androidNode.AddChild( appNode );
    }

    TStringSet::const_iterator d = javaSourceDirs.begin();
    while ( d != javaSourceDirs.end() )
    {
        CORE::CDataNode node;
        node.SetName( "JavaSources" );
        node.SetAttribute( "Path", (*d) );
        androidNode.AddChild( node );
        ++d;
    }

    TStringSet::const_iterator m = mavenDependencies.begin();
    while ( m != mavenDependencies.end() )
    {
        CORE::CDataNode node;
        node.SetName( "MavenDependency" );
        node.SetAttribute( "Coordinate", (*m) );
        androidNode.AddChild( node );
        ++m;
    }

    TPermissionMap::const_iterator p = permissions.begin();
    while ( p != permissions.end() )
    {
        CORE::CDataNode node;
        node.SetName( "Permission" );
        node.SetAttribute( "Name", (*p).first );
        if ( (*p).second )
            node.SetAttribute( "Runtime", "true" );
        androidNode.AddChild( node );
        ++p;
    }

    domRootNode.AddChild( androidNode );
    return true;
}

/*---------------------------------------------------------------------------*/

bool
CAndroidSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode* androidNode = domRootNode.Find( "Android" );
    if ( GUCEF_NULL == androidNode )
        return true;

    CORE::CDataNode::TConstDataNodeSet nodes = androidNode->FindChildrenOfType( "App" );
    if ( !nodes.empty() )
    {
        const CORE::CDataNode* appNode = (*nodes.begin());
        hasApp = true;
        applicationId = appNode->GetAttributeValue( "ApplicationId" ).AsString( applicationId, true );
        label = appNode->GetAttributeValue( "Label" ).AsString( label, true );
        activityClass = appNode->GetAttributeValue( "Activity" ).AsString( activityClass, true );
        versionCode = appNode->GetAttributeValue( "VersionCode" ).AsString( versionCode, true );
        versionName = appNode->GetAttributeValue( "VersionName" ).AsString( versionName, true );
        minSdk = appNode->GetAttributeValue( "MinSdk" ).AsString( minSdk, true );
        screenOrientation = appNode->GetAttributeValue( "Orientation" ).AsString( screenOrientation, true );
        appAssetsDir = appNode->GetAttributeValue( "Assets" ).AsString( appAssetsDir, true );
        if ( applicationId.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CAndroidSettings: <App> element without an ApplicationId" );
            hasApp = false;
        }
    }

    nodes = androidNode->FindChildrenOfType( "JavaSources" );
    CORE::CDataNode::TConstDataNodeSet::const_iterator i = nodes.begin();
    while ( i != nodes.end() )
    {
        CORE::CString path = (*i)->GetAttributeValue( "Path" ).AsString( CORE::CString::Empty, true );
        if ( !path.IsNULLOrEmpty() )
            javaSourceDirs.insert( path );
        ++i;
    }

    nodes = androidNode->FindChildrenOfType( "MavenDependency" );
    i = nodes.begin();
    while ( i != nodes.end() )
    {
        CORE::CString coordinate = (*i)->GetAttributeValue( "Coordinate" ).AsString( CORE::CString::Empty, true );
        if ( !coordinate.IsNULLOrEmpty() )
            mavenDependencies.insert( coordinate );
        ++i;
    }

    nodes = androidNode->FindChildrenOfType( "Permission" );
    i = nodes.begin();
    while ( i != nodes.end() )
    {
        CORE::CString name = (*i)->GetAttributeValue( "Name" ).AsString( CORE::CString::Empty, true );
        if ( !name.IsNULLOrEmpty() )
        {
            bool runtime = (*i)->GetAttributeValue( "Runtime" ).AsBool( false, true );
            TPermissionMap::iterator existing = permissions.find( name );
            if ( existing == permissions.end() )
                permissions[ name ] = runtime;
            else
                (*existing).second = (*existing).second || runtime;
        }
        ++i;
    }
    return true;
}

/*---------------------------------------------------------------------------*/

CORE::CICloneable*
CAndroidSettings::Clone( void ) const
{GUCEF_TRACE;

    return new CAndroidSettings( *this );
}

/*---------------------------------------------------------------------------*/

const CORE::CString&
CAndroidSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
