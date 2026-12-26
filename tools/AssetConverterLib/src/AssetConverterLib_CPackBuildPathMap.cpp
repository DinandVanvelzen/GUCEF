/*
 *  AssetConverterLib: the paths of the source files in the packs of a variant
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackBuildPathMap.h"

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

/*-------------------------------------------------------------------------//

//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildPathMap::CPackBuildPathMap( void )
    : m_entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildPathMap::~CPackBuildPathMap()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackBuildPathMap::Add( const CPackBuildPathMapEntry& entry )
{GUCEF_TRACE;

    m_entries.push_back( entry );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPathMap::Build( const CPackProject& project, const CPackBuildPlan& plan, const CORE::CString& variant, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    m_entries.clear();

    bool hasOutput = false;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
        hasOutput = hasOutput || plan.GetOutputs()[ o ].GetVariant() == variant;
    if ( !hasOutput )
    {
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference,
                                                                 "The plan has no output for the variant " + variant );
        problem.SetVariant( variant );
        problems.push_back( problem );
        return false;
    }

    // the main file of each item in each output: what came with another item has no source of its own
    typedef std::pair< const CPackBuildPlanOutput*, const CPackBuildPlanEntry* > TPlace;
    typedef GUCEF::map< CORE::CString, GUCEF::vector< TPlace > > TPlacesOfItem;
    TPlacesOfItem placesOfItem;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
    {
        const CPackBuildPlanOutput& output = plan.GetOutputs()[ o ];
        if ( output.GetVariant() != variant )
            continue;
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& planned = output.GetEntries()[ e ];
            if ( planned.GetFile().IsNULLOrEmpty() && ( planned.GetOwnerItemId().IsNULLOrEmpty() || planned.GetOwnerItemId() == planned.GetItemId() ) )
                placesOfItem[ planned.GetItemId() ].push_back( TPlace( &output, &planned ) );
        }
    }

    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        const CPackProjectItem& item = project.GetItems()[ i ];
        CPackBuildPathMapEntry entry;
        entry.SetSourcePath( CPackBuildReferenceIndex::MakeItemSourcePath( item ) );
        if ( entry.GetSourcePath().IsNULLOrEmpty() )
            continue;
        entry.SetItemId( item.GetId() );
        entry.SetIsRequired( item.IsRequired() );

        TPlacesOfItem::const_iterator places = placesOfItem.find( item.GetId() );
        const bool isPlaced = places != placesOfItem.end();
        for ( size_t e=0; isPlaced && e<(*places).second.size(); ++e )
        {
            const CPackBuildPlanOutput& output = *(*places).second[ e ].first;
            const CPackBuildPlanEntry& planned = *(*places).second[ e ].second;
            CPackBuildPathMapEntry placed( entry );
            placed.SetPackId( output.GetPackId() );
            placed.SetPackPath( planned.GetPackPath() );
            placed.SetSize( planned.GetSize() );
            for ( size_t p=0; p<item.GetPlacements().size(); ++p )
                if ( item.GetPlacements()[ p ].IsPrimary() && item.GetPlacements()[ p ].GetPackId() == output.GetPackId() &&
                     CVfsPaths::WithoutExtension( item.GetPlacements()[ p ].GetPath() ) == CVfsPaths::WithoutExtension( planned.GetPackPath() ) )
                    placed.SetIsPrimary( true );      // a conversion can give the path another ending
            m_entries.push_back( placed );
        }

        // an item that the variant leaves out, so that it differs from a file that is no item
        if ( !isPlaced )
            m_entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPathMap::SetFileFacts( const CORE::CString& packId, const CORE::CString& packPath, UInt64 size, const CORE::CString& sha256 )
{GUCEF_TRACE;

    bool found = false;
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        if ( m_entries[ i ].GetPackId() != packId || m_entries[ i ].GetPackPath() != packPath )
            continue;
        m_entries[ i ].SetSize( size );
        m_entries[ i ].SetSha256( sha256 );
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

const CPackBuildPathMapEntry*
CPackBuildPathMap::Find( const CORE::CString& sourcePath, bool& ambiguous ) const
{GUCEF_TRACE;

    ambiguous = false;
    const CPackBuildPathMapEntry* found = GUCEF_NULL;
    const CPackBuildPathMapEntry* leftOut = GUCEF_NULL;
    bool differ = false;
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        const CPackBuildPathMapEntry& entry = m_entries[ i ];
        if ( entry.GetSourcePath() != sourcePath )
            continue;
        if ( entry.GetPackPath().IsNULLOrEmpty() )
            leftOut = &entry;
        else if ( entry.IsPrimary() )
            return &entry;
        else if ( GUCEF_NULL == found )
            found = &entry;
        else
            differ = differ || found->GetPackPath() != entry.GetPackPath();
    }
    ambiguous = differ;
    return GUCEF_NULL != found ? found : leftOut;
}

/*-------------------------------------------------------------------------*/

const TPackBuildPathMapEntryVector&
CPackBuildPathMap::GetEntries( void ) const
{GUCEF_TRACE;

    return m_entries;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
