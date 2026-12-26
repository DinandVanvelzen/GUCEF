/*
 *  AssetConverterLib: the groom of the scene as a gucefANIMATION definition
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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "AssetConverterLib_CHairConverter.h"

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

const char* const CHairConverter::FileExtension = "guphair";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CHairConverter::ToDefinition( const CAssetScene& scene, UInt32 index, ANIMATION::CHairStrandsDefinition& definition, CConversionReport& report, const CORE::CString& source )
{GUCEF_TRACE;

    if ( (size_t) index >= scene.m_grooms.size() )
    {
        report.AddError( source, "grooms", "groom " + CORE::UInt32ToString( index ) + " is not in the scene: it has " + CORE::UInt64ToString( scene.m_grooms.size() ) );
        return false;
    }
    return ToDefinition( scene.m_grooms[ index ], &scene, definition, report, source );
}

/*-------------------------------------------------------------------------*/

bool
CHairConverter::ToDefinition( const CAssetGroom& groom, const CAssetScene* scene, ANIMATION::CHairStrandsDefinition& definition, CConversionReport& report, const CORE::CString& source )
{GUCEF_TRACE;

    const CORE::CString subject = groom.name.IsNULLOrEmpty() ? CORE::CString( "groom" ) : "groom " + groom.name;
    CORE::CString problem;
    if ( !groom.IsValid( problem ) )
    {
        report.AddError( source, subject, problem + ": the groom is not converted" );
        return false;
    }

    ANIMATION::CHairStrandsDefinition::SContent c;
    c.name = groom.name;
    c.basisType = groom.basisType;
    c.curveType = groom.curveType;

    // the node, the bind mesh and the baked texture of the groom
    if ( groom.node >= 0 )
    {
        if ( GUCEF_NULL == scene || (size_t) groom.node >= scene->m_nodes.size() )
        {
            report.AddError( source, subject, "the node " + CORE::Int32ToString( groom.node ) + " of the groom is not in the scene: the groom is not converted" );
            return false;
        }
        c.nodeName = scene->m_nodes[ groom.node ].name;
    }
    bool hasBinding = false;
    for ( size_t g=0; g<groom.groups.size(); ++g )
        hasBinding = hasBinding || !groom.groups[ g ].bindTriangles.empty();
    if ( groom.bindMesh >= 0 )
    {
        if ( GUCEF_NULL == scene || (size_t) groom.bindMesh >= scene->m_meshes.size() )
        {
            report.AddError( source, subject, "the bind mesh " + CORE::Int32ToString( groom.bindMesh ) + " of the groom is not in the scene: the groom is not converted" );
            return false;
        }
        const CAssetMesh& mesh = scene->m_meshes[ groom.bindMesh ];
        if ( groom.bindSubMesh >= 0 && (size_t) groom.bindSubMesh >= mesh.subMeshes.size() )
        {
            report.AddError( source, subject, "the bind submesh " + CORE::Int32ToString( groom.bindSubMesh ) + " of the mesh " + mesh.name + " is not there: the mesh has " + CORE::UInt64ToString( mesh.subMeshes.size() ) + ": the groom is not converted" );
            return false;
        }
        c.bindMesh = mesh.name;
        c.bindSubMesh = groom.bindSubMesh;
    }
    else if ( hasBinding )
    {
        report.AddError( source, subject, "the strands are bound to triangles but the groom names no bind mesh: the groom is not converted" );
        return false;
    }
    if ( groom.bakedTexture >= 0 )
    {
        if ( GUCEF_NULL == scene || (size_t) groom.bakedTexture >= scene->m_textures.size() )
        {
            report.AddError( source, subject, "the baked texture " + CORE::Int32ToString( groom.bakedTexture ) + " of the groom is not in the scene: the groom is not converted" );
            return false;
        }
        c.bakedTexture = scene->m_textures[ groom.bakedTexture ].m_name;
        c.bakedTextureMinLod = groom.bakedTextureMinLod;
    }

    // the skin: the joints that the binding uses become the bones of the definition
    const CAssetSkin* skin = ( GUCEF_NULL != scene && groom.skin >= 0 && (size_t) groom.skin < scene->m_skins.size() ) ? &scene->m_skins[ groom.skin ] : GUCEF_NULL;
    GUCEF::vector< UInt32 > boneOfJoint( GUCEF_NULL != skin ? skin->joints.size() : 0, ANIMATION::CHairStrandsDefinition::InvalidIndex );

    for ( size_t g=0; g<groom.groups.size(); ++g )
    {
        const CAssetGroomGroup& from = groom.groups[ g ];
        ANIMATION::CHairStrandsDefinition::SGroup to;
        to.name = from.name;
        if ( from.material >= 0 )
        {
            if ( GUCEF_NULL == scene || (size_t) from.material >= scene->m_materials.size() )
            {
                report.AddError( source, subject, "the material " + CORE::Int32ToString( from.material ) + " of the group " + from.name + " is not in the scene: the groom is not converted" );
                return false;
            }
            to.material = scene->m_materials[ from.material ].m_name;
        }
        to.width = from.width;
        to.widthOverride = from.widthOverride;
        to.rootScale = from.rootScale;
        to.tipScale = from.tipScale;
        to.shadowDensity = from.shadowDensity;
        to.strandFirstPoint = from.strandFirstPoint;
        to.strandPointCount = from.strandPointCount;
        to.rootUVs = from.rootUVs;
        to.guide = from.guide;
        to.points = from.points;
        to.widths = from.widths;
        to.colours = from.colours;
        to.physics = from.physics;
        to.interpolation = from.interpolation;
        if ( !from.bindTriangles.empty() )
        {
            if ( GUCEF_NULL == skin )
            {
                report.AddError( source, subject, "the strands of the group " + from.name + " are bound to the joints of the skin " + CORE::Int32ToString( groom.skin ) + ", which the scene does not have: the groom is not converted" );
                return false;
            }
            to.bindTriangles = from.bindTriangles;
            to.bindBarycentrics = from.bindBarycentrics;
            to.bindInfluences = from.bindInfluences;
            to.bindWeights = from.bindWeights;
            to.bindJoints.resize( from.bindJoints.size() );
            for ( size_t i=0; i<from.bindJoints.size(); ++i )
            {
                const UInt32 joint = from.bindJoints[ i ];
                if ( (size_t) joint >= skin->joints.size() || (size_t) skin->joints[ joint ] >= scene->m_nodes.size() )
                {
                    report.AddError( source, subject, "a strand of the group " + from.name + " is bound to joint " + CORE::UInt32ToString( joint ) + " of the skin " + CORE::Int32ToString( groom.skin ) + ", which the scene does not have: the groom is not converted" );
                    return false;
                }
                if ( ANIMATION::CHairStrandsDefinition::InvalidIndex == boneOfJoint[ joint ] )
                {
                    boneOfJoint[ joint ] = (UInt32) c.boneNames.size();
                    c.boneNames.push_back( scene->m_nodes[ skin->joints[ joint ] ].name );
                }
                to.bindJoints[ i ] = boneOfJoint[ joint ];
            }
        }
        c.groups.push_back( to );
    }

    // the levels that draw strands; cards and meshes are meshes of the scene
    for ( size_t l=0; l<groom.lods.size(); ++l )
    {
        const CAssetGroomLod& from = groom.lods[ l ];
        if ( from.geometryType != CAssetGroomLod::GeometryStrands )
        {
            report.AddWarning( source, subject, "level " + CORE::UInt64ToString( l ) + " draws " + from.geometryType + ": " + from.geometryType + " are meshes of the scene and not strand data, the level is not part of the hair file" );
            continue;
        }
        ANIMATION::CHairStrandsDefinition::SLod to;
        to.screenSize = from.screenSize;
        to.curveDecimation = from.curveDecimation;
        to.vertexDecimation = from.vertexDecimation;
        to.angularThreshold = from.angularThreshold;
        to.thicknessScale = from.thicknessScale;
        to.visible = from.visible;
        to.sourceLod = (UInt32) l;
        c.lods.push_back( to );
    }

    ANIMATION::CHairStrandsDefinition converted;
    converted.SetContent( c );
    if ( !converted.IsValid( problem ) )
    {
        report.AddError( source, subject, problem + ": the converted groom is not valid, the groom is not converted" );
        return false;
    }
    definition = converted;
    if ( groom.extras.HasChildren() || groom.extras.GetAttCount() > 0 )
        report.AddInfo( source, subject, "the facts of the source that the hair file has no field for stay in the extras of the asset" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairConverter::ToFile( const ANIMATION::CHairStrandsDefinition& definition, CORE::CDynamicBuffer& bytes, CConversionReport& report, const CORE::CString& source, const CORE::CString& fileName )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !definition.IsValid( problem ) )
    {
        report.AddError( source, fileName, "the hair cannot be written: " + problem );
        return false;
    }
    if ( !CDataFileCodec::IsCodecAvailable( fileName ) )
    {
        report.AddError( source, fileName, "the hair file \"" + fileName + "\" names no data node codec that is registered: the last extension is the codec (\"" + CDataFileCodec::GetCodecName( fileName ) + "\")" );
        return false;
    }
    CORE::CDataNode tree;
    if ( !definition.Serialize( tree ) )
    {
        report.AddError( source, fileName, "the hair cannot be written: an array does not fit the 32 bit size of its text" );
        return false;
    }
    if ( !CDataFileCodec::ToBuffer( tree, fileName, bytes ) )
    {
        report.AddError( source, fileName, "the hair cannot be written with the codec \"" + CDataFileCodec::GetCodecName( fileName ) + "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
