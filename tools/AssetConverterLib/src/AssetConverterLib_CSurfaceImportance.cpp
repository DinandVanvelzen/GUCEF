/*
 *  AssetConverterLib: how much the detail of each place of a mesh matters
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#include "AssetConverterLib_CSurfaceImportance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {
/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CSurfaceImportance::SettingsName = "SurfaceImportance";
const CORE::CString CSurfaceImportance::SettingParts = "parts";
const Float32 CSurfaceImportance::DefaultImportance = 1.5f;
const Float32 CSurfaceImportance::LeastDensity = 0.25f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A vertex counts as important from this value, so that a trace of a joint does not mark it */
const Float32 LeastMarked = 1.05f;

bool
IsUpper( char c )
{GUCEF_TRACE;

    return c >= 'A' && c <= 'Z';
}

bool
IsLower( char c )
{GUCEF_TRACE;

    return c >= 'a' && c <= 'z';
}

/** Whether the word ends with "head" or "hand" */
bool
IsImportantWord( const CORE::CString& word )
{GUCEF_TRACE;

    const CORE::CString lower = word.Lowercase();
    return lower.EndsWith( "head" ) || lower.EndsWith( "hand" );
}

/** The skin of the first node that shows the mesh with one, GUCEF_NULL for none */
const CAssetSkin*
FindSkin( const CAssetScene& scene, UInt32 mesh )
{GUCEF_TRACE;

    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh == (Int32) mesh && scene.m_nodes[ n ].skin >= 0 && (size_t) scene.m_nodes[ n ].skin < scene.m_skins.size() )
            return &scene.m_skins[ (size_t) scene.m_nodes[ n ].skin ];
    return GUCEF_NULL;
}

/** Whether a node of the scene that shows the mesh, or one above it, has the name */
bool
IsBelowNode( const CAssetScene& scene, UInt32 mesh, const CSurfacePart& part )
{GUCEF_TRACE;

    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        if ( scene.m_nodes[ n ].mesh != (Int32) mesh )
            continue;
        Int32 node = (Int32) n;
        for ( size_t step=0; node >= 0 && (size_t) node < scene.m_nodes.size() && step<scene.m_nodes.size(); ++step )
        {
            if ( part.Matches( scene.m_nodes[ (size_t) node ].name ) )
                return true;
            node = scene.m_nodes[ (size_t) node ].parent;
        }
    }
    return false;
}

bool
IsSubMesh( const CAssetScene& scene, UInt32 mesh, UInt32 number, const CSurfacePart& part )
{GUCEF_TRACE;

    const CORE::CString text = CORE::UInt32ToString( number );
    return part.Matches( text ) || part.Matches( scene.m_meshes[ mesh ].name + "/" + text );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfaceImportance::CRule::CRule( void )
    : part()
    , isJoint()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceImportance::CSurfaceImportance( const CAssetScene& scene, UInt32 mesh, const CSurfacePart::TPartVector& parts, bool usesNames )
    : m_scene( scene )
    , m_mesh( mesh )
    , m_rules()
{GUCEF_TRACE;

    if ( mesh >= scene.m_meshes.size() )
        return;
    if ( usesNames )
        AddJoints( CSurfacePart( CSurfacePart::KIND_JOINT, CORE::CString::Empty, DefaultImportance ), true );
    for ( size_t p=0; p<parts.size(); ++p )
    {
        if ( CSurfacePart::KIND_JOINT == parts[ p ].m_kind )
        {
            AddJoints( parts[ p ], false );
            continue;
        }
        if ( CSurfacePart::KIND_NODE == parts[ p ].m_kind && !IsBelowNode( scene, mesh, parts[ p ] ) )
            continue;
        CRule rule;
        rule.part = parts[ p ];
        m_rules.push_back( rule );
    }
}

/*-------------------------------------------------------------------------*/

CSurfaceImportance::~CSurfaceImportance()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSurfaceImportance::AddJoints( const CSurfacePart& part, bool isByName )
{GUCEF_TRACE;

    const CAssetSkin* const skin = FindSkin( m_scene, m_mesh );
    if ( GUCEF_NULL == skin )
        return;
    CRule rule;
    rule.part = part;
    bool hasAny = false;
    for ( size_t j=0; j<skin->joints.size(); ++j )
    {
        // the joints below it belong to it: a jaw, the fingers
        bool isFound = false;
        Int32 node = skin->joints[ j ] < m_scene.m_nodes.size() ? (Int32) skin->joints[ j ] : -1;
        for ( size_t step=0; !isFound && node >= 0 && (size_t) node < m_scene.m_nodes.size() && step<m_scene.m_nodes.size(); ++step )
        {
            const CORE::CString& name = m_scene.m_nodes[ (size_t) node ].name;
            isFound = ( isByName ? IsImportantByName( name ) : part.Matches( name ) ) && std::find( skin->joints.begin(), skin->joints.end(), (UInt32) node ) != skin->joints.end();
            node = m_scene.m_nodes[ (size_t) node ].parent;
        }
        rule.isJoint.push_back( isFound );
        hasAny = hasAny || isFound;
    }
    if ( hasAny )
        m_rules.push_back( rule );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceImportance::IsEven( void ) const
{GUCEF_TRACE;

    return m_rules.empty();
}

/*-------------------------------------------------------------------------*/

void
CSurfaceImportance::GetVertexValues( UInt32 number, const CAssetSubMesh& subMesh, TFloatVector& values ) const
{GUCEF_TRACE;

    values.assign( subMesh.GetVertexCount(), 1.0f );
    for ( size_t r=0; r<m_rules.size(); ++r )
    {
        const CRule& rule = m_rules[ r ];
        const Float32 importance = rule.part.m_importance;
        if ( CSurfacePart::KIND_JOINT == rule.part.m_kind )
        {
            if ( !subMesh.IsSkinned() )
                continue;
            const size_t influences = subMesh.m_influencesPerVertex;
            for ( size_t v=0; v<values.size() && ( v + 1 ) * influences <= subMesh.m_weights.size() && ( v + 1 ) * influences <= subMesh.m_joints.size(); ++v )
            {
                Float32 weight = 0.0f, all = 0.0f;
                for ( size_t i=v * influences; i<( v + 1 ) * influences; ++i )
                {
                    all += subMesh.m_weights[ i ];
                    if ( subMesh.m_joints[ i ] < rule.isJoint.size() && rule.isJoint[ subMesh.m_joints[ i ] ] )
                        weight += subMesh.m_weights[ i ];
                }
                if ( all > 0.0f )
                    values[ v ] += weight / all * ( importance - values[ v ] );
            }
            continue;
        }
        if ( CSurfacePart::KIND_SUBMESH == rule.part.m_kind && !IsSubMesh( m_scene, m_mesh, number, rule.part ) )
            continue;
        if ( CSurfacePart::KIND_MATERIAL == rule.part.m_kind &&
             ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= m_scene.m_materials.size() || !rule.part.Matches( m_scene.m_materials[ (size_t) subMesh.m_materialIndex ].m_name ) ) )
            continue;
        values.assign( values.size(), importance );
    }
}

/*-------------------------------------------------------------------------*/

void
CSurfaceImportance::MarkVertices( UInt32 number, const CAssetSubMesh& subMesh, TFlagVector& flags ) const
{GUCEF_TRACE;

    flags.resize( subMesh.GetVertexCount(), 0 );
    if ( IsEven() )
        return;
    TFloatVector values;
    GetVertexValues( number, subMesh, values );
    for ( size_t v=0; v<values.size(); ++v )
        if ( values[ v ] > LeastMarked )
            flags[ v ] = 1;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceImportance::GetTriangleDensities( UInt32 number, const CAssetSubMesh& subMesh, TFloatVector& densities ) const
{GUCEF_TRACE;

    densities.assign( subMesh.GetTriangleCount(), 1.0f );
    if ( IsEven() )
        return;
    TFloatVector values;
    GetVertexValues( number, subMesh, values );
    for ( size_t t=0; t<densities.size(); ++t )
    {
        Float32 sum = 0.0f;
        for ( size_t c=0; c<3; ++c )
            sum += subMesh.m_indices[ t*3+c ] < values.size() ? values[ subMesh.m_indices[ t*3+c ] ] : 1.0f;
        densities[ t ] = std::max( LeastDensity, sum / 3.0f );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceImportance::ReadParts( const CAssetScene& scene, CSurfacePart::TPartVector& parts, bool& usesNames, CORE::CString& problem )
{GUCEF_TRACE;

    parts.clear();
    const CORE::CDataNode* const settings = scene.m_settings.FindChild( SettingsName );
    const CORE::CDataNode* const list = GUCEF_NULL != settings ? settings->FindChild( SettingParts ) : GUCEF_NULL;
    usesNames = GUCEF_NULL == list;
    return GUCEF_NULL == list || CSurfacePart::Deserialize( *list, parts, problem );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceImportance::CheckParts( const CAssetScene& scene, const CORE::CString& reportSource, CConversionReport& report )
{GUCEF_TRACE;

    CSurfacePart::TPartVector parts;
    CORE::CString problem;
    bool usesNames = true;
    if ( !ReadParts( scene, parts, usesNames, problem ) )
    {
        report.AddError( reportSource, SettingsName, problem );
        return false;
    }
    for ( size_t p=0; p<parts.size(); ++p )
        if ( !HasPart( scene, parts[ p ] ) )
            report.AddWarning( reportSource, SettingsName, "the asset has no " + CSurfacePart::KindToString( parts[ p ].m_kind ) + " with the name " + parts[ p ].m_name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceImportance::HasPart( const CAssetScene& scene, const CSurfacePart& part )
{GUCEF_TRACE;

    if ( CSurfacePart::KIND_NODE == part.m_kind )
    {
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
            if ( part.Matches( scene.m_nodes[ n ].name ) )
                return true;
        return false;
    }
    if ( CSurfacePart::KIND_MATERIAL == part.m_kind )
    {
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            if ( part.Matches( scene.m_materials[ m ].m_name ) )
                return true;
        return false;
    }
    if ( CSurfacePart::KIND_SUBMESH == part.m_kind )
    {
        for ( UInt32 m=0; m<(UInt32) scene.m_meshes.size(); ++m )
            for ( UInt32 s=0; s<(UInt32) scene.m_meshes[ m ].subMeshes.size(); ++s )
                if ( IsSubMesh( scene, m, s, part ) )
                    return true;
        return false;
    }
    for ( size_t k=0; k<scene.m_skins.size(); ++k )
        for ( size_t j=0; j<scene.m_skins[ k ].joints.size(); ++j )
            if ( scene.m_skins[ k ].joints[ j ] < scene.m_nodes.size() && part.Matches( scene.m_nodes[ scene.m_skins[ k ].joints[ j ] ].name ) )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceImportance::IsImportantByName( const CORE::CString& jointName )
{GUCEF_TRACE;

    // words: letters of one case, or a capital and what follows it
    const char* const text = jointName.C_String();
    CORE::CString word;
    for ( const char* c=text; 0 != *c; ++c )
    {
        const bool isLetter = IsUpper( *c ) || IsLower( *c );
        if ( ( !isLetter || ( IsUpper( *c ) && c > text && IsLower( *( c - 1 ) ) ) ) && !word.IsNULLOrEmpty() )
        {
            if ( IsImportantWord( word ) )
                return true;
            word.Clear();
        }
        if ( isLetter )
            word += *c;
    }
    return IsImportantWord( word );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
