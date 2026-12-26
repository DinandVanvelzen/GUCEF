/*
 *  assetpluginUNREAL: Brings the materials of the slots of a mesh into the scene: resolves the instance chains and maps the parameters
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#include "assetpluginUNREAL_CUnrealMaterialMapper.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#include "assetpluginUNREAL_CUnrealWindDescriptor.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#include "assetpluginUNREAL_CUnrealMaterialLowering.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealParameterCollectionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H
#include "assetpluginUNREAL_CUnrealSubsurfaceProfileConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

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

/** The index of the material that was made for the object path before, or -1 */
/** The source texture entries of the textures of a material graph: the name prefix and the slot */
static const char* const GraphTexturePrefix = "materialGraph:";

/** The names of what a lowering could not do, as one text */
static CORE::CString
JoinNames( const CORE::CString::StringSet& names )
{GUCEF_TRACE;

    CORE::CString text;
    for ( CORE::CString::StringSet::const_iterator n = names.begin(); n != names.end(); ++n )
        text += ( text.IsNULLOrEmpty() ? "" : ", " ) + (*n);
    return text;
}

/*-------------------------------------------------------------------------*/

static Int32
FindMaterial( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath )
{
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
        if ( scene.m_materials[ m ].m_source.properties.GetAttributeValue( "objectPath" ).AsString() == objectPath )
            return (Int32) m;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialImporter::AddMaterialsOfMesh( const CUnrealPackage& package                 ,
                                             const CUnrealSkeletalMesh& mesh               ,
                                             const CUnrealObjectPathResolver& resolver     ,
                                             ASSETCONVERTER::CAssetScene& scene            ,
                                             ASSETCONVERTER::CConversionReport& report     ,
                                             GUCEF::vector< Int32 >& slotMaterials         )
{GUCEF_TRACE;

    AddMaterialsOfSlots( package, mesh.GetMaterialSlots(), resolver, scene, report, slotMaterials );
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialImporter::AddMaterialsOfSlots( const CUnrealPackage& package                                  ,
                                              const CUnrealSkeletalMesh::TMaterialSlotVector& materialSlots  ,
                                              const CUnrealObjectPathResolver& resolver                      ,
                                              ASSETCONVERTER::CAssetScene& scene                             ,
                                              ASSETCONVERTER::CConversionReport& report                      ,
                                              GUCEF::vector< Int32 >& slotMaterials                          )
{GUCEF_TRACE;

    slotMaterials.assign( materialSlots.size(), -1 );
    for ( size_t s=0; s<materialSlots.size(); ++s )
    {
        const CUnrealSkeletalMesh::SMaterialSlot& slot = materialSlots[ s ];
        CORE::CString objectPath;
        if ( slot.material.IsImport() && slot.material.ToImportIndex() < package.GetImports().size() )
            objectPath = package.GetImportPath( slot.material.ToImportIndex() );
        else
        if ( slot.material.IsExport() && slot.material.ToExportIndex() < package.GetExports().size() )
            objectPath = package.GetExportPath( slot.material.ToExportIndex() );

        const CORE::CString slotName = slot.slotName.IsNULLOrEmpty() ? "slot" + CORE::UInt64ToString( s ) : slot.slotName;
        slotMaterials[ s ] = AddMaterialOfPath( objectPath, slotName, resolver, scene, report );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialImporter::AttachGraph( UInt32 index                                         ,
                                      const ASSETCONVERTER::CAssetMaterialGraph& graph     ,
                                      const CUnrealMaterialLowering::TValueMap& values     ,
                                      const CORE::CString::StringMap& textures             ,
                                      const CUnrealObjectPathResolver& resolver            ,
                                      ASSETCONVERTER::CAssetScene& scene                   ,
                                      ASSETCONVERTER::CConversionReport& report            )
{GUCEF_TRACE;

    // the graph once per hash; the values of this instance in the extension
    scene.SetMaterialGraph( index, graph );
    // the collections the graph reads: the cooker writes them as the .gupmpc of the graph
    CUnrealParameterCollectionConverter::AddCollectionsOfGraph( graph, resolver, scene, report );
    CORE::CDataNode* extension = scene.m_materials[ index ].m_extensions.FindChild( "GUCEF_material_graph" );
    CORE::CDataNode* parameters = GUCEF_NULL != extension ? extension->AddChild( "parameters", GUCEF_DATATYPE_OBJECT ) : GUCEF_NULL;
    for ( CUnrealMaterialLowering::TValueMap::const_iterator v = values.begin(); GUCEF_NULL != parameters && v != values.end(); ++v )
    {
        CORE::CDataNode::TVariantVector list;
        for ( size_t i=0; i<(*v).second.size(); ++i )
            list.push_back( CORE::CVariant( (*v).second[ i ] ) );
        parameters->SetValuesOfChildByName( (*v).first, list );
    }
    // the textures of the graph: CUnrealTextureConverter::AttachToMaterials() converts them and writes the textureBindings
    for ( CORE::CString::StringMap::const_iterator t = textures.begin(); t != textures.end(); ++t )
    {
        CORE::CDataNode* slot = scene.m_materials[ index ].m_source.textures.AddChild( GraphTexturePrefix + (*t).first, GUCEF_DATATYPE_OBJECT );
        slot->SetAttribute( "object", (*t).second );
        slot->SetAttribute( "slot", CORE::CString( CUnrealTextureConverter::MaterialGraphSlot ) );
        slot->SetAttribute( "graphTexture", (*t).first );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialImporter::AddMaterialOfPath( const CORE::CString& objectPath                  ,
                                            const CORE::CString& slotName                    ,
                                            const CUnrealObjectPathResolver& resolver        ,
                                            ASSETCONVERTER::CAssetScene& scene               ,
                                            ASSETCONVERTER::CConversionReport& report        )
{GUCEF_TRACE;

    const Int32 known = objectPath.IsNULLOrEmpty() ? -1 : FindMaterial( scene, objectPath );
    if ( known >= 0 )
        return known;

    ASSETCONVERTER::CAssetMaterial material;
    ASSETCONVERTER::CAssetMaterialGraph graph;
    CUnrealMaterialLowering::TValueMap graphValues;
    CORE::CString::StringMap graphTextures;
    bool hasGraph = false;
    CORE::CString vfsPath;
    if ( !objectPath.IsNULLOrEmpty() && resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindUsesMaterial, vfsPath ) )
    {
        CUnrealResolvedMaterial resolved;
        if ( CUnrealMaterialInstanceReader::Resolve( vfsPath, resolver, resolved ) )
        {
            CUnrealMaterialMapper::Map( resolved, resolved.name.IsNULLOrEmpty() ? slotName : resolved.name, material, report );
            // the whole material as a graph; else, for the wind, its world position offset alone; else the PBR factors of the mapper
            CUnrealMaterialLowering lowering( resolved );
            const bool hasOffset = lowering.HasWorldPositionOffset();
            hasGraph = lowering.Lower( graph );
            CORE::CString profileProblem;
            if ( hasGraph && "subsurfaceProfile" == graph.shadingModel )
            {
                // the graph names the profile by its object path: the scene holds the converted profile under that name
                if ( CUnrealSubsurfaceProfileConverter::AddProfileOfPath( graph.subsurfaceProfile, resolver, scene, profileProblem ) < 0 )
                    hasGraph = false;
                else
                    report.AddInfo( "unreal", material.m_name, "subsurface profile " + graph.subsurfaceProfile + ": the transmission of the engine (the extinction scale and normal scale applied to the shadow depth) is carried as the regular transmission of the profile, which the runtime applies when the graph has a thickness output; this material has none" );
            }
            if ( !hasGraph )
            {
                report.AddInfo( "unreal", material.m_name, "material graph: " + ( profileProblem.IsNULLOrEmpty() ? JoinNames( lowering.GetUnsupported() ) : "the shading model subsurfaceProfile (" + profileProblem + ")" ) + " is not supported: the material uses its PBR factors" );
                if ( hasOffset )
                {
                    hasGraph = lowering.LowerWorldPositionOffset( graph );
                    if ( !hasGraph )
                        report.AddWarning( "unreal", material.m_name, "world position offset: " + JoinNames( lowering.GetUnsupported() ) + " is not supported: the material has no WPO" );
                }
            }
            if ( hasGraph )
            {
                graphValues = lowering.GetParameterValues();
                graphTextures = lowering.GetTextures();
            }
            const bool hasOffsetGraph = hasGraph && graph.outputs.end() != graph.outputs.find( "worldPositionOffset" );
            CUnrealWindDescriptor::Apply( resolved.graph, resolved, material, report, hasOffsetGraph );
            material.m_source.properties.SetAttribute( "objectPath", objectPath );
        }
        else
        {
            report.AddWarning( "unreal", slotName, "The material " + objectPath + " cannot be read: " + ( resolved.problems.empty() ? CORE::CString( "unknown reason" ) : resolved.problems[ 0 ] ) );
            material.m_name = slotName;
            material.m_source.properties.SetAttribute( "objectPath", objectPath );
        }
    }
    else
    {
        // engine content or content of a plugin that is not in the pack
        report.AddWarning( "unreal", slotName, objectPath.IsNULLOrEmpty() ? CORE::CString( "The material slot refers to no material: a default material is used" ) : "The material " + objectPath + " is not in the pack: a default material is used" );
        material.m_name = slotName;
        if ( !objectPath.IsNULLOrEmpty() )
            material.m_source.properties.SetAttribute( "objectPath", objectPath );
    }
    scene.m_materials.push_back( material );
    const Int32 index = (Int32) scene.m_materials.size() - 1;
    if ( hasGraph )
        AttachGraph( (UInt32) index, graph, graphValues, graphTextures, resolver, scene, report );
    return index;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
