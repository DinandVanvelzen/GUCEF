/*
 *  AssetConverterLib: the post-processor that reduces the meshes of an asset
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

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#include "AssetConverterLib_CSurfaceTransferMethodSelector.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CSILHOUETTEFINDER_H
#include "AssetConverterLib_CSilhouetteFinder.h"
#define ASSETCONVERTERLIB_CSILHOUETTEFINDER_H
#endif /* ASSETCONVERTERLIB_CSILHOUETTEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"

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

const CORE::CString CSimplifyMeshesPostProcessor::TypeName = "SimplifyMeshes";
const CORE::CString CSimplifyMeshesPostProcessor::ExtrasName = "reducedMeshes";

/** The settings of the step that takes the surface of the source meshes */
static const CORE::CString TransferSettingsName = "TransferSurface";

/** The outlines get no more than one vertex per this many triangles of the target: a closed mesh has one vertex per two */
static const UInt32 TrianglesPerOutlineVertex = 6;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whether particles, a batch of instances or a groom show the mesh */
bool
IsShownWithoutNode( const CAssetScene& scene, UInt32 mesh )
{GUCEF_TRACE;

    const Int32 index = (Int32) mesh;
    for ( size_t b=0; b<scene.instanceBatches.size(); ++b )
        if ( scene.instanceBatches[ b ].mesh == index )
            return true;
    for ( size_t p=0; p<scene.particleSystems.size(); ++p )
    {
        if ( scene.particleSystems[ p ].renderer.mesh == index )
            return true;
        for ( size_t e=0; e<scene.particleSystems[ p ].meshParticles.meshes.size(); ++e )
            if ( scene.particleSystems[ p ].meshParticles.meshes[ e ].mesh == index )
                return true;
    }
    for ( size_t g=0; g<scene.grooms.size(); ++g )
        for ( size_t l=0; l<scene.grooms[ g ].lods.size(); ++l )
            for ( size_t m=0; m<scene.grooms[ g ].lods[ l ].groupMeshes.size(); ++m )
                if ( scene.grooms[ g ].lods[ l ].groupMeshes[ m ] == index )
                    return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Marks the vertices of the important parts of a mesh. The parts were checked before */
void
MarkImportantParts( const CAssetScene& scene, UInt32 mesh, const CAssetMesh& shown, bool usesNames, CMeshSimplifyGuide& guide )
{GUCEF_TRACE;

    CSurfacePart::TPartVector parts;
    CORE::CString problem;
    bool isOpen = true;
    CSurfaceImportance::ReadParts( scene, parts, isOpen, problem );
    const CSurfaceImportance importance( scene, mesh, parts, isOpen && usesNames );
    if ( importance.IsEven() )
        return;
    guide.isImportant.resize( shown.subMeshes.size() );
    for ( size_t s=0; s<shown.subMeshes.size(); ++s )
        importance.MarkVertices( (UInt32) s, shown.subMeshes[ s ], guide.isImportant[ s ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSimplifyMeshesPostProcessor::CSimplifyMeshesPostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSimplifyMeshesPostProcessor::~CSimplifyMeshesPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CSimplifyMeshesPostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    // 5: with a transfer of the surface the reduction goes by the view
    // 6: important parts keep more vertices
    // 7: levels of detail and shapes of colliders take no share of the triangles; a mesh that is laid out again has normals of its own shape; reductions keep their
    //    shape and have the normals of their faces; the levels of the settings are those of the asset when it has them
    // 8: every card of foliage stays at its place and with its size
    return 8;
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    CMeshSimplifySettings simplify;
    CORE::CString problem;
    // settings that are not allowed are for Process() to report
    return ( !simplify.Deserialize( settings, problem ) || simplify.HasTarget() || !simplify.levels.empty() ) && !scene.meshes.empty();
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report )
{GUCEF_TRACE;

    CMeshSimplifySettings simplify;
    CORE::CString problem;
    if ( !simplify.Deserialize( settings, problem ) )
    {
        report.AddError( TypeName, "settings", problem );
        return false;
    }
    if ( simplify.HasTarget() && !CSurfaceImportance::CheckParts( scene, TypeName, report ) )
        return false;
    SimplifyScene( scene, simplify, report );
    AddLevels( scene, simplify, report );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::KeepsSource( const CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* transfer = scene.settings.FindChild( TransferSettingsName );
    if ( GUCEF_NULL == transfer )
        return false;
    CSurfaceTransferSettings::TMethod method = CSurfaceTransferSettings::METHOD_AUTO;
    CSurfaceTransferSettings::StringToMethod( transfer->GetAttributeValueOrChildValueByName( "method" ).AsString(), method );
    return CSurfaceTransferSettings::METHOD_LEAVE != method;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::GetAssetTriangles( const CAssetScene& scene, TMeshShareVector& shares )
{GUCEF_TRACE;

    // the nodes below one that is a further level, with that one
    GUCEF::vector< bool > isLowerLevel( scene.nodes.size(), false );
    bool hasLowerLevels = false;
    for ( size_t g=0; g<scene.lodGroups.size(); ++g )
        for ( size_t l=1; l<scene.lodGroups[ g ].levels.size(); ++l )
        {
            const UInt32 node = scene.lodGroups[ g ].levels[ l ].node;
            if ( node < isLowerLevel.size() && node != scene.lodGroups[ g ].levels[ 0 ].node )
                isLowerLevel[ node ] = hasLowerLevels = true;
        }

    shares.assign( scene.meshes.size(), MESHSHARE_COUNTED );
    GUCEF::vector< bool > isInFirst( scene.meshes.size(), false ), isInLower( scene.meshes.size(), false ), isCollider( scene.meshes.size(), false );
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        const CAssetNode& node = scene.nodes[ n ];
        for ( size_t c=0; c<node.colliders.size(); ++c )
            if ( node.colliders[ c ].meshIndex >= 0 && (size_t) node.colliders[ c ].meshIndex < isCollider.size() )
                isCollider[ (size_t) node.colliders[ c ].meshIndex ] = true;
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.meshes.size() )
            continue;
        bool isLower = false;
        Int32 at = (Int32) n;
        for ( size_t step=0; hasLowerLevels && !isLower && at >= 0 && (size_t) at < scene.nodes.size() && step<=scene.nodes.size(); ++step )
        {
            isLower = isLowerLevel[ (size_t) at ];
            at = scene.nodes[ (size_t) at ].parent;
        }
        if ( isLower )
            isInLower[ (size_t) node.mesh ] = true;
        else
            isInFirst[ (size_t) node.mesh ] = true;
    }

    UInt32 counted = 0, all = 0;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
    {
        const UInt32 triangles = scene.meshes[ m ].GetTriangleCount();
        all += triangles;
        if ( !isInFirst[ m ] && isInLower[ m ] )
            shares[ m ] = MESHSHARE_LOWERLEVEL;
        else
        if ( !isInFirst[ m ] && isCollider[ m ] && !IsShownWithoutNode( scene, (UInt32) m ) )
            shares[ m ] = MESHSHARE_COLLISION;
        else
            counted += triangles;
    }
    return counted > 0 ? counted : all;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::GetLevelTargets( const CAssetScene& scene, const CMeshSimplifySettings& settings, const TMeshShareVector& shares, CAssetSubMesh::TUInt32Vector& targets )
{GUCEF_TRACE;

    targets.assign( scene.meshes.size(), 0 );
    if ( settings.levels.empty() )
        return 0;
    CAssetSubMesh::TUInt32Vector levelOfNode( scene.nodes.size(), 0 ), levelOfMesh( scene.meshes.size(), 0 ), triangles;
    for ( size_t g=0; g<scene.lodGroups.size(); ++g )
        for ( size_t l=1; l<scene.lodGroups[ g ].levels.size(); ++l )
            if ( scene.lodGroups[ g ].levels[ l ].node < levelOfNode.size() )
                levelOfNode[ scene.lodGroups[ g ].levels[ l ].node ] = (UInt32) l;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        const Int32 mesh = scene.nodes[ n ].mesh;
        if ( mesh < 0 || (size_t) mesh >= shares.size() || MESHSHARE_LOWERLEVEL != shares[ (size_t) mesh ] )
            continue;
        UInt32 level = 0;
        Int32 at = (Int32) n;
        for ( size_t step=0; 0 == level && at >= 0 && (size_t) at < scene.nodes.size() && step<=scene.nodes.size(); ++step )
        {
            level = levelOfNode[ (size_t) at ];
            at = scene.nodes[ (size_t) at ].parent;
        }
        // a mesh of several levels is that of the finest
        UInt32& known = levelOfMesh[ (size_t) mesh ];
        if ( level > 0 && ( 0 == known || level < known ) )
            known = level;
    }
    for ( size_t m=0; m<levelOfMesh.size(); ++m )
        if ( levelOfMesh[ m ] > 0 )
        {
            if ( triangles.size() < levelOfMesh[ m ] )
                triangles.resize( levelOfMesh[ m ], 0 );
            triangles[ levelOfMesh[ m ] - 1 ] += scene.meshes[ m ].GetTriangleCount();
        }
    for ( size_t m=0; m<levelOfMesh.size(); ++m )
        if ( levelOfMesh[ m ] > 0 && levelOfMesh[ m ] <= settings.levels.size() )
        {
            const Float64 part = (Float64) settings.levels[ levelOfMesh[ m ] - 1 ] / (Float64) std::max( 1u, triangles[ levelOfMesh[ m ] - 1 ] );
            targets[ m ] = std::max( 1u, (UInt32) ( part * scene.meshes[ m ].GetTriangleCount() + 0.5 ) );
        }
    return (UInt32) triangles.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::AddLevels( CAssetScene& scene, const CMeshSimplifySettings& settings, CConversionReport& report )
{GUCEF_TRACE;

    TMeshShareVector shares;
    const UInt32 assetTriangles = GetAssetTriangles( scene, shares );
    if ( settings.levels.empty() || 0 == assetTriangles )
        return 0;

    UInt32 changed = 0;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        if ( scene.nodes[ n ].mesh < 0 )
            continue;
        CAssetLodGroup* group = GUCEF_NULL;
        bool hasLevels = false;
        for ( size_t g=0; g<scene.lodGroups.size(); ++g )
            for ( size_t l=0; l<scene.lodGroups[ g ].levels.size(); ++l )
                if ( scene.lodGroups[ g ].levels[ l ].node == n )
                {
                    group = &scene.lodGroups[ g ];
                    hasLevels = group->levels.size() > 1;
                }
        if ( hasLevels )
        {
            // SimplifyScene() has given them the triangles of the settings
            continue;
        }
        if ( GUCEF_NULL == group )
        {
            scene.nodes[ n ].lodGroup = (Int32) scene.lodGroups.size();
            scene.lodGroups.push_back( CAssetLodGroup() );
            group = &scene.lodGroups.back();
            group->name = scene.nodes[ n ].name;
            group->AddLevel( (UInt32) n, -1.0f );
        }
        group->generated.clear();
        group->autoScreenSize = true;
        for ( size_t l=0; l<settings.levels.size(); ++l )
        {
            // a mesh that has no more triangles than the level is good for it as it is
            if ( settings.levels[ l ] >= assetTriangles )
                continue;
            CAssetLodGroup::SGeneratedLevel level;
            level.lodIndex = (UInt32) group->generated.size() + 1;
            level.screenRelativeHeight = l < settings.screenSizes.size() ? settings.screenSizes[ l ] : -1.0f;
            level.percentTriangles = (Float32) settings.levels[ l ] / (Float32) assetTriangles;
            level.criterion = "triangles";
            level.pixelError = settings.pixelError;
            level.weights = settings.levelWeights;
            group->generated.push_back( level );
        }
        ++changed;
    }
    return changed;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimplifyMeshesPostProcessor::SimplifyScene( CAssetScene& scene, const CMeshSimplifySettings& settings, CConversionReport& report )
{GUCEF_TRACE;

    TMeshShareVector shares;
    const UInt32 assetTriangles = GetAssetTriangles( scene, shares );
    CAssetSubMesh::TUInt32Vector levelTargets;
    const UInt32 authoredLevels = GetLevelTargets( scene, settings, shares, levelTargets );
    if ( authoredLevels > 0 && settings.levels.size() > authoredLevels )
        report.AddSkipped( TypeName, scene.name, "the asset has " + CORE::UInt32ToString( authoredLevels ) + " further levels of detail of its own: the settings have the triangles of " + CORE::UInt32ToString( (UInt32) settings.levels.size() ) );
    if ( authoredLevels > 0 && !settings.screenSizes.empty() )
        report.AddSkipped( TypeName, scene.name, "the asset has levels of detail of its own: they keep their screen sizes" );
    if ( !settings.HasTarget() && 0 == authoredLevels )
        return 0;
    const bool keepsSource = KeepsSource( scene );
    CSurfaceTransferSettings transfer;
    CORE::CString problem;
    // settings that are not allowed are for the later step to report
    if ( keepsSource )
        transfer.Deserialize( *scene.settings.FindChild( TransferSettingsName ), problem );
    UInt32 reducedMeshes = 0;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
    {
        const UInt32 triangles = scene.meshes[ m ].GetTriangleCount();
        if ( triangles < 2 || triangles < settings.minTriangles || ( !settings.HasTarget() && 0 == levelTargets[ m ] ) )
            continue;
        if ( !CIndexOrderOptimiser::CanRenumber( scene, (UInt32) m ) )
        {
            report.AddSkipped( TypeName, scene.meshes[ m ].name, "a cloth addresses the vertices by their number: the mesh is not reduced" );
            continue;
        }
        if ( MESHSHARE_COLLISION == shares[ m ] )
        {
            report.AddInfo( TypeName, scene.meshes[ m ].name, "the mesh is only the shape of a collider: it stays as it is" );
            continue;
        }
        const UInt32 target = levelTargets[ m ] > 0 ? levelTargets[ m ] : settings.GetTargetTriangles( triangles, assetTriangles );
        if ( levelTargets[ m ] >= triangles )
        {
            report.AddInfo( TypeName, scene.meshes[ m ].name, "the level has no more triangles than the settings give it: it stays as it is" );
            continue;
        }
        CAssetMesh reduced;
        CMeshSimplifyLevel level;
        UInt32 hiddenCount = 0;
        bool isReduced = false;
        if ( keepsSource )
        {
            CHiddenTriangleFinder::TTrianglesVector hidden, none;
            if ( transfer.removesHidden )
                hiddenCount = CHiddenTriangleFinder::Find( scene, (UInt32) m, transfer.GetLowestView(), hidden );
            CAssetMesh shown( scene.meshes[ m ] );
            const bool isRemoved = hiddenCount > 0 && CHiddenTriangleFinder::CanRemove( scene, (UInt32) m );
            if ( isRemoved )
                CHiddenTriangleFinder::Remove( shown, hidden );
            else
                hiddenCount = 0;
            // the method is only certain before the reduction when so few triangles are left
            const bool isNewLayout = !( settings.maxDeviation > 0.0f ) && ( CSurfaceTransferSettings::METHOD_NEWLAYOUT == transfer.method ||
                                     ( CSurfaceTransferSettings::METHOD_AUTO == transfer.method && (Float32) target < CSurfaceTransferMethodSelector::LeastTrianglePart * (Float32) shown.GetTriangleCount() ) ) &&
                                     CTransferSurfacePostProcessor::CanReplaceLayout( scene, (UInt32) m );
            isReduced = ReduceForTransfer( scene, (UInt32) m, shown, isRemoved ? none : hidden, settings, transfer, target, isNewLayout, reduced, level );
            if ( isReduced || isRemoved )
            {
                if ( scene.surfaceTransferSource.AddMesh( (UInt32) m, scene.meshes[ m ] ) && isRemoved )
                    scene.surfaceTransferSource.SetHiddenTriangles( (UInt32) m, hidden );
                if ( isReduced && isNewLayout )
                    scene.surfaceTransferSource.SetNeedsLayout( (UInt32) m, target );
            }
            if ( !isReduced && isRemoved )
                reduced = shown;
        }
        else
        {
            // without a transfer only parts that the settings name count
            CMeshSimplifyGuide guide;
            MarkImportantParts( scene, (UInt32) m, scene.meshes[ m ], false, guide );
            isReduced = CMeshSimplifier::Simplify( scene, scene.meshes[ m ], settings, target, reduced, level, &guide );
        }
        if ( !isReduced && 0 == hiddenCount )
        {
            report.AddInfo( TypeName, scene.meshes[ m ].name, "the mesh has no triangles to spare for these settings: it stays as it is" );
            continue;
        }
        scene.meshes[ m ] = reduced;
        ++reducedMeshes;
        CORE::CString text = isReduced ? level.ToString() : CORE::CString( "the rest has no triangles to spare for these settings" );
        if ( hiddenCount > 0 )
            text = CORE::UInt32ToString( hiddenCount ) + " triangles that no view shows are left out; " + text;
        report.AddInfo( TypeName, scene.meshes[ m ].name, text );

        // the sidecar tells it too: a conversion that is taken from the cache has no report of its steps
        CORE::CDataNode* list = scene.extras.FindChild( ExtrasName );
        if ( GUCEF_NULL == list )
            list = scene.extras.AddChild( ExtrasName, GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* made = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        made->SetAttribute( "mesh", scene.meshes[ m ].name );
        made->SetAttribute( "sourceTriangles", triangles );
        made->SetAttribute( "triangles", scene.meshes[ m ].GetTriangleCount() );
        if ( hiddenCount > 0 )
            made->SetAttribute( "hiddenTriangles", hiddenCount );
        made->SetAttribute( "result", text );
    }
    return reducedMeshes;
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::ReduceForTransfer( const CAssetScene& scene, UInt32 mesh, const CAssetMesh& shown, const CHiddenTriangleFinder::TTrianglesVector& hidden, const CMeshSimplifySettings& settings, const CSurfaceTransferSettings& transfer, UInt32 targetTriangles, bool isLaidOutAgain, CAssetMesh& reduced, CMeshSimplifyLevel& level )
{GUCEF_TRACE;

    CMeshSimplifyGuide guide;
    guide.isLaidOutAgain = isLaidOutAgain;
    if ( transfer.keepsOutlines )
        CSilhouetteFinder::Find( scene, mesh, shown, hidden, transfer.GetLowestView(), std::max( 1u, targetTriangles / TrianglesPerOutlineVertex ), guide.isImportant );
    MarkImportantParts( scene, mesh, shown, true, guide );
    return CMeshSimplifier::Simplify( scene, shown, settings, targetTriangles, reduced, level, &guide );
}

/*-------------------------------------------------------------------------*/

bool
CSimplifyMeshesPostProcessor::ReadOption( const CORE::CString& option, const CORE::CString& value, CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( "simplify" == option )
    {
        const bool isPercentage = value.EndsWith( "%" );
        const Float32 number = CORE::StringToFloat( isPercentage ? value.SubstrFromRange( 0, value.Length() - 1 ) : value, -1.0f );
        if ( isPercentage || number < 2.0f )
        {
            const Float32 ratio = isPercentage ? number / 100.0f : number;
            if ( !( ratio > 0.0f && ratio < 1.0f ) )
            {
                problem = "give a number of triangles from 2, a part between 0 and 1 or a percentage";
                return false;
            }
            settings.SetAttribute( "ratio", ratio );
        }
        else
            settings.SetAttribute( "triangles", CORE::StringToUInt32( value, 0 ) );
    }
    else
    if ( "simplify-error" == option )
    {
        const Float32 deviation = CORE::StringToFloat( value, -1.0f );
        if ( !( deviation > 0.0f && deviation <= 1.0f ) )
        {
            problem = "give a part of the size of the mesh, above 0 and up to 1";
            return false;
        }
        settings.SetAttribute( "maxDeviation", deviation );
    }
    else
    {
        const Int32 equals = value.HasChar( '=', true );
        CORE::CDataNode known;
        CMeshSimplifySettings defaults;
        defaults.Serialize( known );
        const CORE::CString name = equals > 0 ? value.SubstrFromRange( 0, (UInt32) equals ) : CORE::CString::Empty;
        if ( name.IsNULLOrEmpty() || ( !known.GetAttributeValue( name ).IsInitialized() && "triangles" != name && "ratio" != name && "maxDeviation" != name && "maxCardScale" != name ) )
        {
            problem = "give <name>=<value> with a setting of the reduction";
            return false;
        }
        settings.SetAttribute( name, value.SubstrFromRange( (UInt32) equals + 1, value.Length() ) );
    }
    CMeshSimplifySettings check;
    return check.Deserialize( settings, problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
