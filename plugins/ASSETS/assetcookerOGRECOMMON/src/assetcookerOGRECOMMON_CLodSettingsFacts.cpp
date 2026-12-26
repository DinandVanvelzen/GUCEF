/*
 *  assetcookerOGRECOMMON: the LOD settings of the source asset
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

#include <math.h>

#include "assetcookerOGRECOMMON_CLodSettingsFacts.h"

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLodSettingsFacts::CLodSettingsFacts( void )
    : m_settings( "lodSettings", GUCEF_DATATYPE_OBJECT )
    , m_present( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLodSettingsFacts::~CLodSettingsFacts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLodSettingsFacts::Read( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_settings.Clear();
    m_present = false;
    const CORE::CDataNode* rig = sidecar.FindChild( "rig" );
    const CORE::CDataNode* settings = GUCEF_NULL == rig ? GUCEF_NULL : rig->FindChild( "lodSettings" );
    if ( GUCEF_NULL == settings )
        return false;
    m_settings = *settings;
    m_present = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLodSettingsFacts::IsPresent( void ) const
{GUCEF_TRACE;

    return m_present;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CLodSettingsFacts::FindGroup( UInt32 lod ) const
{GUCEF_TRACE;

    const CORE::CDataNode* groups = m_settings.FindChild( "groups" );
    if ( GUCEF_NULL == groups )
        return GUCEF_NULL;
    UInt32 index = 0;
    for ( CORE::CDataNode::const_iterator g = groups->ConstBegin(); g != groups->ConstEnd(); ++g, ++index )
        if ( index == lod )
            return *g;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodSettingsFacts::GetGroupCount( void ) const
{GUCEF_TRACE;

    const CORE::CDataNode* groups = m_settings.FindChild( "groups" );
    return GUCEF_NULL == groups ? 0 : (UInt32) groups->GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

bool
CLodSettingsFacts::FindPlatformValue( const CORE::CDataNode& valueNode, const ASSETCONVERTER::CCookProfile& profile, CORE::CVariant& value )
{GUCEF_TRACE;

    const CORE::CDataNode* platforms = valueNode.FindChild( "platforms" );
    if ( GUCEF_NULL == platforms )
        return false;
    const CORE::CString key = ( profile.m_platform.IsNULLOrEmpty() ? profile.m_name : profile.m_platform ).Lowercase();
    for ( UInt32 a=0; GUCEF_NULL != platforms->GetAttribute( a ); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = platforms->GetAttribute( a );
        if ( attribute->first.Lowercase() == key )
        {
            value = attribute->second;
            return true;
        }
    }
    for ( CORE::CDataNode::const_iterator c = platforms->ConstBegin(); c != platforms->ConstEnd(); ++c )
    {
        if ( (*c)->GetName().Lowercase() == key )
        {
            value = (*c)->GetValue();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodSettingsFacts::GetMinLod( const ASSETCONVERTER::CCookProfile& profile ) const
{GUCEF_TRACE;

    const CORE::CDataNode* minLod = m_settings.FindChild( "minLod" );
    if ( GUCEF_NULL == minLod )
        return profile.m_minLod;
    CORE::CVariant value;
    if ( FindPlatformValue( *minLod, profile, value ) )
        return value.AsUInt32( 0 );
    return minLod->GetAttributeValueOrChildValueByName( "default" ).AsUInt32( profile.m_minLod );
}

/*-------------------------------------------------------------------------*/

Float32
CLodSettingsFacts::GetScreenSize( UInt32 lod, const ASSETCONVERTER::CCookProfile& profile ) const
{GUCEF_TRACE;

    const CORE::CDataNode* group = FindGroup( lod );
    const CORE::CDataNode* size = GUCEF_NULL == group ? GUCEF_NULL : group->FindChild( "screenSize" );
    if ( GUCEF_NULL == size )
        return 0.0f;
    CORE::CVariant value;
    if ( FindPlatformValue( *size, profile, value ) )
        return value.AsFloat32( 0.0f );
    return size->GetAttributeValueOrChildValueByName( "default" ).AsFloat32( 0.0f );
}

/*-------------------------------------------------------------------------*/

Float32
CLodSettingsFacts::GetHysteresis( UInt32 lod ) const
{GUCEF_TRACE;

    const CORE::CDataNode* group = FindGroup( lod );
    return GUCEF_NULL == group ? 0.0f : group->GetAttributeValueOrChildValueByName( "hysteresis" ).AsFloat32( 0.0f );
}

/*-------------------------------------------------------------------------*/

UInt32
CLodSettingsFacts::BuildReductionTable( const ASSETCONVERTER::CCookProfile& profile, UInt32 firstLod, UInt32 baseVertices, UInt32 baseTriangles, CLodTable::TLevelVector& levels, CORE::CString::StringVector& notes ) const
{GUCEF_TRACE;

    levels.clear();
    bool trianglesAsVertices = false;
    bool otherCriterion = false;
    for ( UInt32 lod=( firstLod > 1 ? firstLod : 1 ); lod<GetGroupCount(); ++lod )
    {
        const CORE::CDataNode* group = FindGroup( lod );
        const CORE::CDataNode* reduction = GUCEF_NULL == group ? GUCEF_NULL : group->FindChild( "reduction" );
        const Float32 screenSize = GetScreenSize( lod, profile );
        if ( GUCEF_NULL == reduction || screenSize <= 0.0f )
            continue;

        const CORE::CString criterion = reduction->GetAttributeValueOrChildValueByName( "terminationCriterion" ).AsString();
        const Float32 trianglesKept = MATH::Clamp01( reduction->GetAttributeValueOrChildValueByName( "trianglesPercentage" ).AsFloat32( 1.0f ) );
        const Float32 verticesKept = MATH::Clamp01( reduction->GetAttributeValueOrChildValueByName( "verticesPercentage" ).AsFloat32( 1.0f ) );
        const Float32 maxTriangles = reduction->GetAttributeValueOrChildValueByName( "maxTriangles" ).AsFloat32( 0.0f );
        const Float32 maxVertices = reduction->GetAttributeValueOrChildValueByName( "maxVertices" ).AsFloat32( 0.0f );

        // a maximum that the settings do not state is -1: the other one decides
        const Float32 byVertices = baseVertices > 0 && maxVertices > 0.0f ? MATH::Clamp01( maxVertices / (Float32) baseVertices ) : -1.0f;
        const Float32 byTriangles = baseTriangles > 0 && maxTriangles > 0.0f ? MATH::Clamp01( maxTriangles / (Float32) baseTriangles ) : -1.0f;
        Float32 kept = 1.0f;
        if ( criterion.HasSubstr( "AbsTriangleOrVert" ) >= 0 )
        {
            kept = byVertices > byTriangles ? byVertices : byTriangles;
            trianglesAsVertices = true;
        }
        else
        if ( criterion.HasSubstr( "AbsNumOfTriangles" ) >= 0 )
        {
            kept = byTriangles;
            trianglesAsVertices = true;
        }
        else
        if ( criterion.HasSubstr( "AbsNumOfVerts" ) >= 0 )
        {
            kept = byVertices;
        }
        else
        if ( criterion.HasSubstr( "TriangleOrVert" ) >= 0 )
        {
            kept = trianglesKept > verticesKept ? trianglesKept : verticesKept;
            trianglesAsVertices = true;
        }
        else
        if ( criterion.HasSubstr( "NumOfVerts" ) >= 0 )
        {
            kept = verticesKept;
        }
        else
        {
            otherCriterion = !( criterion.HasSubstr( "NumOfTriangles" ) >= 0 || criterion.IsNULLOrEmpty() );
            kept = trianglesKept;
            trianglesAsVertices = true;
        }
        if ( kept < 0.0f )
            kept = 1.0f;

        if ( kept >= 1.0f )
            continue;
        CLodLevel level;
        level.SetScreenRelativeHeight( screenSize );
        level.SetReduction( 1.0f - kept );
        level.SetHysteresis( GetHysteresis( lod ) );
        levels.push_back( level );
    }
    if ( trianglesAsVertices )
        notes.push_back( "the LOD reduction by triangle count is applied as a reduction of the vertex count" );
    if ( otherCriterion )
        notes.push_back( "a LOD reduction has a termination criterion that is not known: the triangle percentage is used" );
    if ( !levels.empty() )
        notes.push_back( "the importances and the method of the LOD reduction settings are not used: Ogre reduces the vertices of the mesh in its own way" );
    return (UInt32) levels.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
