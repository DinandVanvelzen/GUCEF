/*
 *  assetcookerOGRENEXT: The cooked material graphs of a scene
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

#include <algorithm>

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CMaterialGraphSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphSet::CMaterialGraphSet( void )
    : m_entries()
    , m_textureFiles()
    , m_files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphSet::AddNames( const CORE::CString::StringVector& names, CORE::CString::StringVector& all )
{GUCEF_TRACE;

    for ( size_t n=0; n<names.size(); ++n )
        if ( std::find( all.begin(), all.end(), names[ n ] ) == all.end() )
            all.push_back( names[ n ] );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphSet::Cook( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CORE::CString::StringVector& materialNames, OGRECOMMON::CMaterialGraphCook& cook, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    // CDecalArrayCook runs the graphs of the materials that only decals have
    GUCEF::set< Int32 > ofDecals;
    for ( size_t d=0; d<decals.size(); ++d )
        ofDecals.insert( decals[ d ].material );
    for ( size_t s=0; s<scene.m_meshes.size(); ++s )
        for ( size_t p=0; p<scene.m_meshes[ s ].subMeshes.size(); ++p )
            ofDecals.erase( scene.m_meshes[ s ].subMeshes[ p ].m_materialIndex );
    // a graph takes the whole surface: one that is made of plain values would lose the vertex colours that belong to the base colour
    GUCEF::set< Int32 > tinted;
    for ( size_t s=0; s<scene.m_meshes.size(); ++s )
        for ( size_t p=0; p<scene.m_meshes[ s ].subMeshes.size(); ++p )
            if ( scene.m_meshes[ s ].subMeshes[ p ].HasBaseColourTint() )
                tinted.insert( scene.m_meshes[ s ].subMeshes[ p ].m_materialIndex );

    for ( size_t m=0; m<scene.m_materials.size() && m<materialNames.size(); ++m )
    {
        if ( ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == scene.m_materials[ m ].m_domain && ofDecals.end() != ofDecals.find( (Int32) m ) )
            continue;
        SEntry entry;
        if ( !cook.Cook( materialNames[ m ], scene.m_materials[ m ], entry.graph, tinted.end() == tinted.find( (Int32) m ) ) )
            continue;
        CORE::CString problem;
        if ( !entry.facts.Build( entry.graph.graph, problem ) )
        {
            report.AddApproximation( COgreNextCooker::TargetName, scene.m_materials[ m ].m_name, "the material graph is not applied: " + problem );
            continue;
        }
        const CORE::CString::StringVector& ignored = entry.facts.GetIgnoredOutputs();
        CORE::CString list;
        for ( size_t i=0; i<ignored.size(); ++i )
            list += ( 0 == i ? "" : ", " ) + ignored[ i ];
        if ( !list.IsNULLOrEmpty() )
            report.AddApproximation( COgreNextCooker::TargetName, scene.m_materials[ m ].m_name, "the PBS does not have these parts of the material graph: " + list );
        for ( size_t t=0; t<entry.graph.textures.size(); ++t )
            AddNames( entry.graph.textures[ t ].files, m_textureFiles );
        AddNames( entry.graph.files, m_files );
        m_entries[ (Int32) m ] = entry;
    }
}

/*-------------------------------------------------------------------------*/

const OGRECOMMON::CMaterialGraphCook::SCookedGraph*
CMaterialGraphSet::GetGraph( Int32 materialIndex ) const
{GUCEF_TRACE;

    TEntryMap::const_iterator i = m_entries.find( materialIndex );
    return i != m_entries.end() ? &(*i).second.graph : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSet::HasOwnGraph( Int32 materialIndex ) const
{GUCEF_TRACE;

    const OGRECOMMON::CMaterialGraphCook::SCookedGraph* graph = GetGraph( materialIndex );
    return GUCEF_NULL != graph && !graph->isTemplate;
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphFacts*
CMaterialGraphSet::GetFacts( Int32 materialIndex ) const
{GUCEF_TRACE;

    TEntryMap::const_iterator i = m_entries.find( materialIndex );
    return i != m_entries.end() ? &(*i).second.facts : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialGraphSet::GetTextureFiles( void ) const
{GUCEF_TRACE;

    return m_textureFiles;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialGraphSet::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
