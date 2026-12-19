/*
 *  assetpluginUNREAL: decides which Chaos outfit and cloth assets of a character are worn and which skeletal meshes they replace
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H
#include "assetpluginUNREAL_CUnrealOutfitSelection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H ? */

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

CUnrealOutfitSelection::CUnrealOutfitSelection( void )
    : m_packages()
    , m_classes()
    , m_dataflows()
    , m_imports()
    , m_principalPackages()
    , m_graphs()
    , m_characterGraphs()
    , m_worn()
    , m_sources()
    , m_isAnyWorn( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitSelection::Clear( void )
{GUCEF_TRACE;

    m_packages.clear();
    m_classes.clear();
    m_dataflows.clear();
    m_imports.clear();
    m_principalPackages.clear();
    m_graphs.clear();
    m_characterGraphs.clear();
    m_worn.clear();
    m_sources.clear();
    m_isAnyWorn = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealOutfitSelection::AddOutfit( const CORE::CString& packageName, const CORE::CString& className, const CORE::CString& dataflowPackage, const CORE::CString::StringVector& importedSkeletalMeshes )
{GUCEF_TRACE;

    m_packages.push_back( packageName );
    m_classes.push_back( className );
    m_dataflows.push_back( dataflowPackage );
    m_imports.push_back( importedSkeletalMeshes );
    m_worn.push_back( false );
    return (UInt32) m_packages.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitSelection::AddWardrobePrincipal( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const Int32 dot = objectPath.HasChar( '.' );
    m_principalPackages.insert( dot < 0 ? objectPath : objectPath.SubstrToIndex( (UInt32) dot, true ) );
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitSelection::AddDataflowGraph( const CORE::CString& packageName, const CORE::CString::StringVector& skeletalMeshPackages, bool isOfCharacter )
{GUCEF_TRACE;

    m_graphs[ packageName ] = skeletalMeshPackages;
    if ( isOfCharacter )
        m_characterGraphs.insert( packageName );
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitSelection::Select( void )
{GUCEF_TRACE;

    m_sources.clear();
    m_isAnyWorn = false;
    bool anyNamed = false;
    bool anyOutfitAsset = false;
    GUCEF::vector< bool > named( m_packages.size(), false );
    for ( size_t i=0; i<m_packages.size(); ++i )
    {
        named[ i ] = m_principalPackages.find( m_packages[ i ] ) != m_principalPackages.end();
        anyNamed = anyNamed || named[ i ];
        anyOutfitAsset = anyOutfitAsset || "ChaosOutfitAsset" == m_classes[ i ];
    }
    for ( size_t i=0; i<m_packages.size(); ++i )
    {
        for ( size_t s=0; s<m_imports[ i ].size(); ++s )
            m_sources.insert( m_imports[ i ][ s ] );
        TSourceMap::const_iterator graph = m_graphs.find( m_dataflows[ i ] );
        if ( graph != m_graphs.end() )
            for ( size_t s=0; s<(*graph).second.size(); ++s )
                m_sources.insert( (*graph).second[ s ] );
        m_worn[ i ] = anyNamed ? named[ i ] : ( !anyOutfitAsset || "ChaosOutfitAsset" == m_classes[ i ] );
        m_isAnyWorn = m_isAnyWorn || m_worn[ i ];
    }

    // the graphs of the character that no outfit names directly feed the cloth assets the outfits are made from
    if ( m_isAnyWorn )
    {
        for ( CORE::CString::StringSet::const_iterator name=m_characterGraphs.begin(); name!=m_characterGraphs.end(); ++name )
        {
            TSourceMap::const_iterator graph = m_graphs.find( *name );
            if ( graph != m_graphs.end() )
                for ( size_t s=0; s<(*graph).second.size(); ++s )
                    m_sources.insert( (*graph).second[ s ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealOutfitSelection::GetOutfitCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_packages.size();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitSelection::IsWorn( UInt32 outfit ) const
{GUCEF_TRACE;

    return outfit < m_worn.size() && m_worn[ outfit ];
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitSelection::IsAnyWorn( void ) const
{GUCEF_TRACE;

    return m_isAnyWorn;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitSelection::IsOutfitSource( const CORE::CString& skeletalMeshPackage ) const
{GUCEF_TRACE;

    return m_isAnyWorn && m_sources.find( skeletalMeshPackage ) != m_sources.end();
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
