/*
 *  assetpluginUNREAL: the settings of a groom binding asset (GroomBindingAsset)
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include "assetpluginUNREAL_CUnrealGroomBinding.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealGroomBinding::CUnrealGroomBinding( void )
    : m_name()
    , m_groom()
    , m_sourceSkeletalMesh()
    , m_targetSkeletalMesh()
    , m_sourceMeshLod( 0 )
    , m_targetMeshMinLod( 0 )
    , m_renderRootCounts()
    , m_guideRootCounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealGroomBinding::Read( CUnrealPackage& package, UInt32 exportIndex, CORE::CString& error )
{GUCEF_TRACE;

    *this = CUnrealGroomBinding();
    if ( exportIndex >= package.GetExports().size() )
    {
        error = "The export does not exist";
        return false;
    }
    m_name = package.GetExports()[ exportIndex ].objectName;
    CUnrealArchiveReader reader;
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, "GroomBindingAsset" ) )
    {
        error = "The properties of the groom binding " + m_name + " cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealObjectProperties values( root );
    m_groom = values.GetString( "Groom" );
    m_sourceSkeletalMesh = values.GetString( "SourceSkeletalMesh" );
    m_targetSkeletalMesh = values.GetString( "TargetSkeletalMesh" );
    m_sourceMeshLod = values.GetInt32( "SourceMeshUsedLOD", 0 );
    m_targetMeshMinLod = values.GetInt32( "TargetMeshUsedMinLOD", 0 );
    const UInt32 groups = values.GetCount( "GroupInfos" );
    for ( UInt32 g=0; g<groups; ++g )
    {
        const CORE::CString base = "GroupInfos/" + CORE::UInt32ToString( g ) + "/";
        m_renderRootCounts.push_back( values.GetInt32( base + "RenRootCount", 0 ) );
        m_guideRootCounts.push_back( values.GetInt32( base + "SimRootCount", 0 ) );
    }
    if ( m_groom.IsNULLOrEmpty() )
    {
        error = "The groom binding " + m_name + " names no groom";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealGroomBinding::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealGroomBinding::GetGroom( void ) const
{GUCEF_TRACE;

    return m_groom;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealGroomBinding::GetSourceSkeletalMesh( void ) const
{GUCEF_TRACE;

    return m_sourceSkeletalMesh;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealGroomBinding::GetTargetSkeletalMesh( void ) const
{GUCEF_TRACE;

    return m_targetSkeletalMesh;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealGroomBinding::GetSourceMeshLod( void ) const
{GUCEF_TRACE;

    return m_sourceMeshLod;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealGroomBinding::GetTargetMeshMinLod( void ) const
{GUCEF_TRACE;

    return m_targetMeshMinLod;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomBinding::TInt32Vector&
CUnrealGroomBinding::GetRenderRootCounts( void ) const
{GUCEF_TRACE;

    return m_renderRootCounts;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomBinding::TInt32Vector&
CUnrealGroomBinding::GetGuideRootCounts( void ) const
{GUCEF_TRACE;

    return m_guideRootCounts;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
