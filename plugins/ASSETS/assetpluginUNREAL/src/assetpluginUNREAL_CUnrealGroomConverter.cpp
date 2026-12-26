/*
 *  assetpluginUNREAL: converts a read groom asset into a groom of the intermediate scene, bound to a skinned submesh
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

#ifndef ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#include "AssetConverterLib_CHairRootBinder.h"
#define ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#endif /* ASSETCONVERTERLIB_CHAIRROOTBINDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include "assetpluginUNREAL_CUnrealGroomConverter.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The settings of one LOD entry of HairGroupsLOD/<group>/LODs/<lod> */
bool
ReadLod( const CUnrealObjectProperties& values, const CORE::CString& base, ASSETCONVERTER::CAssetGroomLod& lod, CORE::CString& problem )
{GUCEF_TRACE;

    lod.curveDecimation = (Float32) values.GetDouble( base + "CurveDecimation", 1.0 );
    lod.vertexDecimation = (Float32) values.GetDouble( base + "VertexDecimation", 1.0 );
    lod.angularThreshold = (Float32) values.GetDouble( base + "AngularThreshold", 1.0 );
    lod.screenSize = (Float32) values.GetDouble( base + "ScreenSize", 1.0 );
    lod.thicknessScale = (Float32) values.GetDouble( base + "ThicknessScale", 1.0 );
    lod.visible = values.GetBool( base + "bVisible", true );
    const CORE::CString enumerator = values.GetString( base + "GeometryType", "EGroomGeometryType::Strands" );
    lod.geometryType = CUnrealGroomConverter::GeometryTypeOf( enumerator );
    if ( lod.geometryType.IsNULLOrEmpty() )
    {
        problem = "the geometry type " + enumerator + " of " + base + " is not known";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The card or helmet mesh sources of the asset as data: group, LOD, mesh object path, material slot */
void
ListMeshSources( const CUnrealObjectProperties& values, const CORE::CString& property, CORE::CDataNode& extras )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( property );
    if ( 0 == count )
        return;
    CORE::CDataNode* list = extras.AddChild( property == "HairGroupsCards" ? "cards" : "meshes", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = property + "/" + CORE::UInt32ToString( i ) + "/";
        CORE::CDataNode* entry = list->AddChild( "source" );
        entry->SetAttribute( "group", values.GetInt32( base + "GroupIndex", 0 ) );
        entry->SetAttribute( "lod", values.GetInt32( base + "LODIndex", 0 ) );
        entry->SetAttribute( "mesh", values.GetString( base + "ImportedMesh" ) );
        entry->SetAttribute( "materialSlot", values.GetString( base + "MaterialSlotName" ) );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnrealGroomConverter::GeometryTypeOf( const CORE::CString& enumerator )
{GUCEF_TRACE;

    const Int32 colon = enumerator.HasSubstr( "::", false );
    const CORE::CString value = colon < 0 ? enumerator : enumerator.CutChars( (UInt32) colon + 2, true );
    if ( "Strands" == value )
        return ASSETCONVERTER::CAssetGroomLod::GeometryStrands;
    if ( "Cards" == value )
        return ASSETCONVERTER::CAssetGroomLod::GeometryCards;
    if ( "Meshes" == value )
        return ASSETCONVERTER::CAssetGroomLod::GeometryMeshes;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealGroomConverter::AddGroom( const CUnrealGroomReader& groom                   ,
                                 const CUnrealGroomBinding* binding                ,
                                 Int32 bindMesh                                    ,
                                 Int32 bindSubMesh                                 ,
                                 Int32 skin                                        ,
                                 Int32 node                                        ,
                                 const ASSETCONVERTER::CAssetSubMesh* source       ,
                                 ASSETCONVERTER::CAssetScene& scene                ,
                                 ASSETCONVERTER::CConversionReport& report         ,
                                 Int32& groomIndex                                 )
{GUCEF_TRACE;

    groomIndex = -1;
    const CORE::CString& name = groom.GetName();

    // the curves: polylines only
    CORE::CString unsupported;
    for ( CORE::CString::StringSet::const_iterator b=groom.GetBasisTypes().begin(); b!=groom.GetBasisTypes().end(); ++b )
        if ( "NoBasis" != (*b) )
            unsupported += ( unsupported.IsNULLOrEmpty() ? "basis " : ", basis " ) + (*b);
    for ( CORE::CString::StringSet::const_iterator c=groom.GetCurveTypes().begin(); c!=groom.GetCurveTypes().end(); ++c )
        if ( "Linear" != (*c) )
            unsupported += ( unsupported.IsNULLOrEmpty() ? "type " : ", type " ) + (*c);
    if ( !unsupported.IsNULLOrEmpty() )
    {
        report.AddSkipped( "unreal", name, "Groom " + name + ": its curves have the " + unsupported + "; the hair description of the asset names the basis and the type but holds no order or knots per curve (the attributes that are not read are listed in the report), so the evaluation of the points of such curves cannot be derived from it and a polyline through them is not what the engine draws: the groom is not converted" );
        return false;
    }

    const CUnrealObjectProperties values( groom.GetProperties() );
    const UInt32 groupCount = values.GetCount( "HairGroupsInfo" );
    if ( 0 == groupCount )
    {
        report.AddError( "unreal", name, "The groom " + name + " has no hair groups" );
        return false;
    }
    const CUnrealGroomReader::TInt32Vector& vertexCounts = groom.GetStrandVertexCounts();
    const CUnrealGroomReader::TInt32Vector& groupIds = groom.GetStrandGroupIds();
    const CUnrealGroomReader::TInt32Vector& guides = groom.GetStrandGuides();
    const UInt32 strandCount = groom.GetStrandCount();
    if ( ( !groupIds.empty() && groupIds.size() != strandCount ) || ( !guides.empty() && guides.size() != strandCount ) )
    {
        report.AddError( "unreal", name, "The strand attributes of the groom " + name + " do not have one value per strand" );
        return false;
    }

    ASSETCONVERTER::CAssetGroom out;
    out.name = name;
    out.skin = bindMesh >= 0 ? skin : -1;
    out.node = node;
    out.bindMesh = bindMesh;
    out.bindSubMesh = bindMesh >= 0 ? bindSubMesh : -1;
    out.basisType = groom.GetBasisTypes().empty() ? CORE::CString::Empty : *groom.GetBasisTypes().begin();
    out.curveType = groom.GetCurveTypes().empty() ? CORE::CString::Empty : *groom.GetCurveTypes().begin();

    // the first point of every strand
    GUCEF::vector< UInt32 > firstPoint( strandCount, 0 );
    {
        UInt32 point = 0;
        for ( UInt32 s=0; s<strandCount; ++s )
        {
            firstPoint[ s ] = point;
            point += (UInt32) vertexCounts[ s ];
        }
    }

    const CUnrealGroomReader::TFloatVector& positions = groom.GetPositions();
    const CUnrealGroomReader::TFloatVector& widths = groom.GetWidths();
    const CUnrealGroomReader::TFloatVector& colours = groom.GetColours();
    const CUnrealGroomReader::TFloatVector& rootUVs = groom.GetRootUVs();
    UInt32 assigned = 0;
    for ( UInt32 g=0; g<groupCount; ++g )
    {
        const CORE::CString info = "HairGroupsInfo/" + CORE::UInt32ToString( g ) + "/";
        const CORE::CString rendering = "HairGroupsRendering/" + CORE::UInt32ToString( g ) + "/";
        const Int32 groupId = values.GetInt32( info + "GroupID", (Int32) g );
        ASSETCONVERTER::CAssetGroomGroup group;
        group.name = "group " + CORE::Int32ToString( groupId );
        group.width = (Float32) values.GetDouble( rendering + "GeometrySettings/HairWidth", 0.0 );
        group.widthOverride = values.GetBool( rendering + "GeometrySettings/HairWidth_Override", false );
        group.rootScale = (Float32) values.GetDouble( rendering + "GeometrySettings/HairRootScale", 1.0 );
        group.tipScale = (Float32) values.GetDouble( rendering + "GeometrySettings/HairTipScale", 1.0 );
        group.shadowDensity = (Float32) values.GetDouble( rendering + "ShadowSettings/HairShadowDensity", 1.0 );
        if ( !group.widthOverride && widths.size() != positions.size() / 3 )
        {
            report.AddError( "unreal", name, "Group " + CORE::Int32ToString( groupId ) + " of the groom " + name + " takes the width of its points, but the hair description has no groom_width per point" );
            return false;
        }
        const CORE::CString slot = values.GetString( rendering + "MaterialSlotName" );
        group.extras.SetAttribute( "materialSlot", slot );
        for ( UInt32 m=0; m<values.GetCount( "HairGroupsMaterials" ); ++m )
            if ( values.GetString( "HairGroupsMaterials/" + CORE::UInt32ToString( m ) + "/SlotName" ) == slot )
                group.extras.SetAttribute( "material", values.GetString( "HairGroupsMaterials/" + CORE::UInt32ToString( m ) + "/Material" ) );
        const CORE::CDataNode* physics = values.Find( "HairGroupsPhysics/" + CORE::UInt32ToString( g ) );
        if ( GUCEF_NULL != physics )
            group.physics = *physics;
        const CORE::CDataNode* interpolation = values.Find( "HairGroupsInterpolation/" + CORE::UInt32ToString( g ) );
        if ( GUCEF_NULL != interpolation )
            group.interpolation = *interpolation;

        for ( UInt32 s=0; s<strandCount; ++s )
        {
            const Int32 strandGroup = groupIds.empty() ? 0 : groupIds[ s ];
            if ( strandGroup != groupId )
                continue;
            ++assigned;
            if ( 0 == group.strandFirstPoint.size() && groom.GetStrandGroupNames().size() == strandCount )
                group.name = groom.GetStrandGroupNames()[ s ];
            const UInt32 first = firstPoint[ s ];
            const UInt32 count = (UInt32) vertexCounts[ s ];
            group.strandFirstPoint.push_back( (UInt32) ( group.points.size() / 3 ) );
            group.strandPointCount.push_back( count );
            group.points.insert( group.points.end(), positions.begin() + (size_t) first * 3, positions.begin() + (size_t) ( first + count ) * 3 );
            if ( !group.widthOverride )
                group.widths.insert( group.widths.end(), widths.begin() + first, widths.begin() + first + count );
            if ( colours.size() == positions.size() )
                group.colours.insert( group.colours.end(), colours.begin() + (size_t) first * 3, colours.begin() + (size_t) ( first + count ) * 3 );
            if ( rootUVs.size() == (size_t) strandCount * 2 )
            {
                group.rootUVs.push_back( rootUVs[ (size_t) s * 2 ] );
                group.rootUVs.push_back( rootUVs[ (size_t) s * 2 + 1 ] );
            }
            group.guide.push_back( guides.empty() || 0 == guides[ s ] ? 0 : 1 );
        }

        // the LODs of the group, kept with the group; the LOD table of the groom is that of group 0
        const CORE::CString lodBase = "HairGroupsLOD/" + CORE::UInt32ToString( g ) + "/LODs";
        const UInt32 lodCount = values.GetCount( lodBase );
        if ( lodCount > 0 )
        {
            CORE::CDataNode* list = group.extras.AddChild( "lods", GUCEF_DATATYPE_ARRAY );
            for ( UInt32 l=0; l<lodCount; ++l )
            {
                ASSETCONVERTER::CAssetGroomLod lod;
                CORE::CString problem;
                if ( !ReadLod( values, lodBase + "/" + CORE::UInt32ToString( l ) + "/", lod, problem ) )
                {
                    report.AddError( "unreal", name, "The groom " + name + ": " + problem );
                    return false;
                }
                CORE::CDataNode entry( "lod" );
                lod.Serialize( entry );
                list->AddChild( entry );
                if ( 0 == g )
                    out.lods.push_back( lod );
            }
        }
        out.groups.push_back( group );
    }
    if ( assigned != strandCount )
    {
        report.AddError( "unreal", name, "The groom " + name + ": " + CORE::UInt32ToString( strandCount - assigned ) + " strands name a group that HairGroupsInfo does not list" );
        return false;
    }
    for ( size_t l=0; l<out.lods.size(); ++l )
        out.lods[ l ].groupMeshes.assign( out.groups.size(), -1 );
    ListMeshSources( values, "HairGroupsCards", out.extras );
    ListMeshSources( values, "HairGroupsMeshes", out.extras );
    const UInt32 meshSources = values.GetCount( "HairGroupsCards" ) + values.GetCount( "HairGroupsMeshes" );
    if ( meshSources > 0 )
        report.AddInfo( "unreal", name, "Groom " + name + ": " + CORE::UInt32ToString( values.GetCount( "HairGroupsCards" ) ) + " card and " + CORE::UInt32ToString( values.GetCount( "HairGroupsMeshes" ) ) +
                        " helmet mesh sources are listed in the groom extras; CUnrealGroomMeshImporter::AddMeshes() imports them and sets groupMeshes" );

    // the binding of the roots
    if ( bindMesh >= 0 )
    {
        if ( (size_t) bindMesh >= scene.m_meshes.size() || bindSubMesh < 0 || (size_t) bindSubMesh >= scene.m_meshes[ (size_t) bindMesh ].subMeshes.size() )
        {
            report.AddError( "unreal", name, "The groom " + name + " is to be bound to a submesh the scene does not have" );
            return false;
        }
        const ASSETCONVERTER::CAssetSubMesh& target = scene.m_meshes[ (size_t) bindMesh ].subMeshes[ (size_t) bindSubMesh ];
        ASSETCONVERTER::CHairRootBinder binder;
        CORE::CString problem;
        if ( !binder.SetTarget( target, source, problem ) )
        {
            report.AddError( "unreal", name, "The groom " + name + " cannot be bound: " + problem );
            return false;
        }
        Float64 largest = 0.0;
        Float64 sum = 0.0;
        UInt64 roots = 0;
        UInt32 frameless = 0;
        for ( size_t g=0; g<out.groups.size(); ++g )
        {
            ASSETCONVERTER::CAssetGroomGroup& group = out.groups[ g ];
            ASSETCONVERTER::CHairRootBinder::TFloatVector rootPoints;
            rootPoints.reserve( group.strandFirstPoint.size() * 3 );
            for ( size_t s=0; s<group.strandFirstPoint.size(); ++s )
                rootPoints.insert( rootPoints.end(), group.points.begin() + (size_t) group.strandFirstPoint[ s ] * 3, group.points.begin() + (size_t) group.strandFirstPoint[ s ] * 3 + 3 );
            ASSETCONVERTER::CHairRootBinder::TFloatVector moved;
            ASSETCONVERTER::CHairRootBinder::TFloatVector distances;
            if ( !binder.Bind( rootPoints, BindInfluences, group.bindTriangles, group.bindBarycentrics, group.bindJoints, group.bindWeights, moved, distances, problem ) )
            {
                report.AddError( "unreal", name, "The groom " + name + " cannot be bound: " + problem );
                return false;
            }
            group.bindInfluences = BindInfluences;
            for ( size_t s=0; s<distances.size(); ++s )
            {
                sum += distances[ s ];
                largest = distances[ s ] > largest ? distances[ s ] : largest;
                ++roots;
            }
            if ( GUCEF_NULL != source )
            {
                // the whole strand follows the frame of its root triangle from the source to the target
                for ( size_t s=0; s<group.strandFirstPoint.size(); ++s )
                {
                    for ( UInt32 p=0; p<group.strandPointCount[ s ]; ++p )
                    {
                        Float32* point = &group.points[ ( (size_t) group.strandFirstPoint[ s ] + p ) * 3 ];
                        const Float32 in[ 3 ] = { point[ 0 ], point[ 1 ], point[ 2 ] };
                        if ( !ASSETCONVERTER::CHairRootBinder::TransferPoint( *source, target, group.bindTriangles[ s ], &group.bindBarycentrics[ s * 3 ], in, point ) && 0 == p )
                            ++frameless;
                    }
                }
            }
        }
        report.AddInfo( "unreal", name, "Groom " + name + ": " + CORE::UInt64ToString( roots ) + " strand roots bound to submesh " + CORE::Int32ToString( bindSubMesh ) + " of " + scene.m_meshes[ (size_t) bindMesh ].name +
                        " with " + CORE::UInt32ToString( BindInfluences ) + " influences; distance root to surface mean " + CORE::DoubleToString( roots > 0 ? sum / (Float64) roots : 0.0 ) +
                        ", largest " + CORE::DoubleToString( largest ) + ( GUCEF_NULL != source ? ", carried from the template source mesh" : "" ) );
        if ( frameless > 0 )
            report.AddWarning( "unreal", name, "Groom " + name + ": " + CORE::UInt32ToString( frameless ) + " strands sit on a degenerate triangle of the source or target: they moved with the triangle point only, without its rotation" );
    }
    else
        report.AddInfo( "unreal", name, "Groom " + name + ": not bound to a mesh; the strands stay where the groom asset has them" );

    if ( GUCEF_NULL != binding )
    {
        const CUnrealGroomBinding::TInt32Vector& counts = binding->GetRenderRootCounts();
        for ( size_t g=0; g<out.groups.size() && g<counts.size(); ++g )
        {
            UInt32 render = 0;
            for ( size_t s=0; s<out.groups[ g ].guide.size(); ++s )
                render += 0 == out.groups[ g ].guide[ s ] ? 1 : 0;
            if ( (Int32) render != counts[ g ] )
                report.AddInfo( "unreal", name, "Group " + CORE::UInt64ToString( g ) + " of the groom has " + CORE::UInt32ToString( render ) + " render strands, the binding " + binding->GetName() + " was made for " + CORE::Int32ToString( counts[ g ] ) );
        }
        out.extras.SetAttribute( "binding", binding->GetName() );
    }

    CORE::CString problem;
    if ( !out.IsValid( problem ) )
    {
        report.AddError( "unreal", name, "The groom " + name + " is not consistent: " + problem );
        return false;
    }
    UInt64 guideCount = 0;
    for ( size_t g=0; g<out.groups.size(); ++g )
        for ( size_t s=0; s<out.groups[ g ].guide.size(); ++s )
            guideCount += out.groups[ g ].guide[ s ];
    report.AddInfo( "unreal", name, "Groom " + name + ": " + CORE::UInt64ToString( out.groups.size() ) + " groups, " + CORE::UInt32ToString( out.GetStrandCount() ) + " strands (" + CORE::UInt64ToString( guideCount ) + " guides), " +
                    CORE::UInt32ToString( out.GetPointCount() ) + " points, " + CORE::UInt64ToString( out.lods.size() ) + " levels of detail" );
    groomIndex = (Int32) scene.m_grooms.size();
    scene.m_grooms.push_back( out );
    return true;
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
