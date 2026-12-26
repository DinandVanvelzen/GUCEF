/*
 *  assetpluginUNREAL: Puts the simple collision of static meshes and physics assets into the scene as colliders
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
#include <algorithm>

#ifndef GUCEF_GEOMETRY_CTQUICKHULL3D_H
#include "gucefGEOMETRY_CTQuickHull3D.h"
#define GUCEF_GEOMETRY_CTQUICKHULL3D_H
#endif /* GUCEF_GEOMETRY_CTQUICKHULL3D_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealCollisionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealPhysicalMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#include "assetpluginUNREAL_CUnrealBodySetupReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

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

const char* const SourceName = "unreal";

/** The colliders that were added, by kind */
struct SCounts
{
    UInt32 boxes;
    UInt32 spheres;
    UInt32 capsules;
    UInt32 convex;
    UInt32 trimesh;

    SCounts( void ) : boxes( 0 ), spheres( 0 ), capsules( 0 ), convex( 0 ), trimesh( 0 ) {}
    UInt32 Total( void ) const { return boxes + spheres + capsules + convex + trimesh; }
};

/*-------------------------------------------------------------------------*/

CORE::CString
DescribeCounts( const SCounts& counts )
{GUCEF_TRACE;

    return CORE::UInt32ToString( counts.Total() ) + " colliders (" + CORE::UInt32ToString( counts.boxes ) + " boxes, " + CORE::UInt32ToString( counts.spheres ) + " spheres, " +
        CORE::UInt32ToString( counts.capsules ) + " capsules, " + CORE::UInt32ToString( counts.convex ) + " convex, " + CORE::UInt32ToString( counts.trimesh ) + " trimesh)";
}

/*-------------------------------------------------------------------------*/

/** Rotates the vector by the quaternion (x, y, z, w) */
void
RotateVector( const Float64 q[ 4 ], const Float64 v[ 3 ], Float64 out[ 3 ] )
{GUCEF_TRACE;

    // v' = v + 2w (u x v) + 2 u x (u x v) with u the vector part
    const Float64 cx = q[ 1 ] * v[ 2 ] - q[ 2 ] * v[ 1 ];
    const Float64 cy = q[ 2 ] * v[ 0 ] - q[ 0 ] * v[ 2 ];
    const Float64 cz = q[ 0 ] * v[ 1 ] - q[ 1 ] * v[ 0 ];
    out[ 0 ] = v[ 0 ] + 2.0 * ( q[ 3 ] * cx + q[ 1 ] * cz - q[ 2 ] * cy );
    out[ 1 ] = v[ 1 ] + 2.0 * ( q[ 3 ] * cy + q[ 2 ] * cx - q[ 0 ] * cz );
    out[ 2 ] = v[ 2 ] + 2.0 * ( q[ 3 ] * cz + q[ 0 ] * cy - q[ 1 ] * cx );
}

/*-------------------------------------------------------------------------*/

/** The node of the name (without regard to case) in the tree below and including the root; -1 when absent */
Int32
FindNodeByName( const ASSETCONVERTER::CAssetScene& scene, UInt32 root, const CORE::CString& name )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > pending;
    pending.push_back( root );
    UInt32 visited = 0;
    while ( !pending.empty() && visited <= scene.m_nodes.size() )
    {
        const UInt32 current = pending.back();
        pending.pop_back();
        ++visited;
        if ( current >= scene.m_nodes.size() )
            continue;
        if ( scene.m_nodes[ current ].name.Equals( name, false ) )
            return (Int32) current;
        for ( size_t c=scene.m_nodes[ current ].children.size(); c>0; --c )
            pending.push_back( scene.m_nodes[ current ].children[ c-1 ] );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The mesh of the node, or of its first child that has one (the first level of detail) */
Int32
MeshOfNode( const ASSETCONVERTER::CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    if ( node >= scene.m_nodes.size() )
        return -1;
    if ( scene.m_nodes[ node ].mesh >= 0 )
        return scene.m_nodes[ node ].mesh;
    for ( size_t c=0; c<scene.m_nodes[ node ].children.size(); ++c )
    {
        const UInt32 child = scene.m_nodes[ node ].children[ c ];
        if ( child < scene.m_nodes.size() && scene.m_nodes[ child ].mesh >= 0 )
            return scene.m_nodes[ child ].mesh;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The index of the export of the class below the export, -1 when there is none */
Int32
FindChildExport( const CUnrealPackage& package, UInt32 outer, const CORE::CString& className )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t i=0; i<exports.size(); ++i )
    {
        if ( exports[ i ].outerIndex.IsExport() && exports[ i ].outerIndex.ToExportIndex() == outer && package.GetClassName( exports[ i ] ) == className )
            return (Int32) i;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The exports the object references of an array property name; only references to exports of the package count */
void
CollectExportRefs( const CUnrealObjectProperties& properties, const CORE::CString& arrayPath, UInt32 exportCount, GUCEF::vector< UInt32 >& refs )
{GUCEF_TRACE;

    const UInt32 count = properties.GetCount( arrayPath );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Int32 index = properties.GetInt32( arrayPath + "/" + CORE::UInt32ToString( i ), 0 );
        if ( index > 0 && CUnrealPackageIndex( index ).ToExportIndex() < exportCount )
            refs.push_back( CUnrealPackageIndex( index ).ToExportIndex() );
    }
}

/*-------------------------------------------------------------------------*/

void
SetVectorAttributes( CORE::CDataNode& node, const Float64 value[ 3 ] )
{GUCEF_TRACE;

    node.SetAttribute( CORE::CString( "x" ), CORE::CVariant( value[ 0 ] ) );
    node.SetAttribute( CORE::CString( "y" ), CORE::CVariant( value[ 1 ] ) );
    node.SetAttribute( CORE::CString( "z" ), CORE::CVariant( value[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

/** Adds the shapes of the body to the node, with the physical material of the body, and counts them by kind */
void
AddBodyShapes( const CUnrealBodySetup& body, const CORE::CString& ownerName, UInt32 node, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, SCounts& counts )
{GUCEF_TRACE;

    const Int32 physicalMaterial = CUnrealPhysicalMaterialReader::AddReferenced( body.physMaterial, resolver, scene, report );
    for ( size_t s=0; s<body.shapes.size(); ++s )
    {
        const Int32 added = CUnrealCollisionConverter::AddShape( body.shapes[ s ], ownerName, node, scene, report );
        if ( added < 0 )
            continue;
        scene.m_nodes[ node ].colliders[ (size_t) added ].physicalMaterial = physicalMaterial;
        switch ( scene.m_nodes[ node ].colliders[ (size_t) added ].shape )
        {
            case ASSETCONVERTER::COLLIDERSHAPE_BOX: ++counts.boxes; break;
            case ASSETCONVERTER::COLLIDERSHAPE_SPHERE: ++counts.spheres; break;
            case ASSETCONVERTER::COLLIDERSHAPE_CAPSULE: ++counts.capsules; break;
            case ASSETCONVERTER::COLLIDERSHAPE_CONVEX: ++counts.convex; break;
            default: ++counts.trimesh; break;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The motion enumerator of a constraint limit as text, empty when absent */
CORE::CString
MotionText( const CUnrealObjectProperties& p, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString text = p.GetString( path );
    const Int32 at = text.HasSubstr( "::" );
    if ( at >= 0 )
        text = text.SubstrToIndex( (UInt32) at + 2, false );
    return text;
}

/*-------------------------------------------------------------------------*/

/** Writes the constraint template into the extras of the child bone node; false when the template has no joint */
bool
AddConstraint( const CUnrealObjectProperties& p, ASSETCONVERTER::CAssetScene& scene, UInt32 meshRootNode, bool& placed )
{GUCEF_TRACE;

    placed = false;
    if ( !p.Has( "DefaultInstance" ) )
        return false;
    const CORE::CString childBone = p.GetString( "DefaultInstance/ConstraintBone1" );
    const CORE::CString parentBone = p.GetString( "DefaultInstance/ConstraintBone2" );
    const Int32 target = FindNodeByName( scene, meshRootNode, childBone );
    if ( target < 0 )
        return true;

    CORE::CDataNode* joint = scene.m_nodes[ (size_t) target ].extras.FindOrAddChild( "physicsConstraint", GUCEF_DATATYPE_OBJECT );
    joint->SetAttribute( CORE::CString( "joint" ), CORE::CVariant( p.GetString( "DefaultInstance/JointName" ) ) );
    joint->SetAttribute( CORE::CString( "parentBone" ), CORE::CVariant( parentBone ) );
    joint->SetAttribute( CORE::CString( "childBone" ), CORE::CVariant( childBone ) );

    CORE::CDataNode* frames = joint->FindOrAddChild( "frames", GUCEF_DATATYPE_OBJECT );
    static const char* const frameNames[ 6 ] = { "Pos1", "PriAxis1", "SecAxis1", "Pos2", "PriAxis2", "SecAxis2" };
    for ( UInt32 f=0; f<6; ++f )
    {
        Float64 value[ 3 ] = { 0.0, 0.0, 0.0 };
        CUnrealTransformMath::ReadVector( p, CORE::CString( "DefaultInstance/" ) + frameNames[ f ], value, GUCEF_NULL );
        SetVectorAttributes( *frames->FindOrAddChild( frameNames[ f ], GUCEF_DATATYPE_OBJECT ), value );
    }

    // the limits are in the profile of the instance, in the instance itself before UE 4.15
    CORE::CDataNode* motions = joint->FindOrAddChild( "motions", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* limits = joint->FindOrAddChild( "limits", GUCEF_DATATYPE_OBJECT );
    if ( p.Has( "DefaultInstance/ProfileInstance" ) )
    {
        const CORE::CString profile = "DefaultInstance/ProfileInstance/";
        motions->SetAttribute( CORE::CString( "linearX" ), CORE::CVariant( MotionText( p, profile + "LinearLimit/XMotion" ) ) );
        motions->SetAttribute( CORE::CString( "linearY" ), CORE::CVariant( MotionText( p, profile + "LinearLimit/YMotion" ) ) );
        motions->SetAttribute( CORE::CString( "linearZ" ), CORE::CVariant( MotionText( p, profile + "LinearLimit/ZMotion" ) ) );
        motions->SetAttribute( CORE::CString( "swing1" ), CORE::CVariant( MotionText( p, profile + "ConeLimit/Swing1Motion" ) ) );
        motions->SetAttribute( CORE::CString( "swing2" ), CORE::CVariant( MotionText( p, profile + "ConeLimit/Swing2Motion" ) ) );
        motions->SetAttribute( CORE::CString( "twist" ), CORE::CVariant( MotionText( p, profile + "TwistLimit/TwistMotion" ) ) );
        limits->SetAttribute( CORE::CString( "linear" ), CORE::CVariant( p.GetDouble( profile + "LinearLimit/Limit", 0.0 ) ) );
        limits->SetAttribute( CORE::CString( "swing1Degrees" ), CORE::CVariant( p.GetDouble( profile + "ConeLimit/Swing1LimitDegrees", 0.0 ) ) );
        limits->SetAttribute( CORE::CString( "swing2Degrees" ), CORE::CVariant( p.GetDouble( profile + "ConeLimit/Swing2LimitDegrees", 0.0 ) ) );
        limits->SetAttribute( CORE::CString( "twistDegrees" ), CORE::CVariant( p.GetDouble( profile + "TwistLimit/TwistLimitDegrees", 0.0 ) ) );
    }
    else
    {
        const CORE::CString instance = "DefaultInstance/";
        motions->SetAttribute( CORE::CString( "linearX" ), CORE::CVariant( MotionText( p, instance + "LinearXMotion" ) ) );
        motions->SetAttribute( CORE::CString( "linearY" ), CORE::CVariant( MotionText( p, instance + "LinearYMotion" ) ) );
        motions->SetAttribute( CORE::CString( "linearZ" ), CORE::CVariant( MotionText( p, instance + "LinearZMotion" ) ) );
        motions->SetAttribute( CORE::CString( "swing1" ), CORE::CVariant( MotionText( p, instance + "AngularSwing1Motion" ) ) );
        motions->SetAttribute( CORE::CString( "swing2" ), CORE::CVariant( MotionText( p, instance + "AngularSwing2Motion" ) ) );
        motions->SetAttribute( CORE::CString( "twist" ), CORE::CVariant( MotionText( p, instance + "AngularTwistMotion" ) ) );
        limits->SetAttribute( CORE::CString( "linear" ), CORE::CVariant( p.GetDouble( instance + "LinearLimitSize", 0.0 ) ) );
        limits->SetAttribute( CORE::CString( "swing1Degrees" ), CORE::CVariant( p.GetDouble( instance + "Swing1LimitAngle", 0.0 ) ) );
        limits->SetAttribute( CORE::CString( "swing2Degrees" ), CORE::CVariant( p.GetDouble( instance + "Swing2LimitAngle", 0.0 ) ) );
        limits->SetAttribute( CORE::CString( "twistDegrees" ), CORE::CVariant( p.GetDouble( instance + "TwistLimitAngle", 0.0 ) ) );
    }
    placed = true;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Opens the export and reads its properties; the reader stands behind them */
bool
OpenBehindProperties( CUnrealPackage& package, UInt32 exportIndex, CUnrealArchiveReader& reader )
{GUCEF_TRACE;

    if ( !package.OpenExportRange( exportIndex, reader ) )
        return false;
    CORE::CDataNode scratch( "root" );
    CUnrealPropertyReader properties( package );
    return properties.ReadExport( reader, scratch, package.GetClassName( package.GetExports()[ exportIndex ] ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  The collision disable table that follows the properties of a physics asset: a count and per entry two body indices and a
 *  32 bit boolean. The table is taken when the bytes that are left match the count, directly or behind a 32 bit flag.
 */
bool
ReadCollisionDisableTable( CUnrealPackage& package, UInt32 exportIndex, GUCEF::vector< Int32 >& pairs )
{GUCEF_TRACE;

    pairs.clear();
    for ( UInt32 skip=0; skip<=4; skip+=4 )
    {
        CUnrealArchiveReader reader;
        if ( !OpenBehindProperties( package, exportIndex, reader ) )
            return false;
        const UInt64 remaining = reader.GetRemaining();
        if ( remaining < (UInt64) skip + 4 || ( skip > 0 && !reader.Skip( skip ) ) )
            return false;
        const Int32 count = reader.ReadInt32();
        if ( reader.HasError() || count < 0 || (UInt64) skip + 4 + (UInt64) count * 12 != remaining )
            continue;
        for ( Int32 i=0; i<count; ++i )
        {
            const Int32 first = reader.ReadInt32();
            const Int32 second = reader.ReadInt32();
            reader.ReadInt32();
            pairs.push_back( first );
            pairs.push_back( second );
        }
        return !reader.HasError();
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CUnrealCollisionConverter::AddStaticMeshColliders( CUnrealPackage& package, UInt32 staticMeshExport, UInt32 meshNode, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( staticMeshExport >= exports.size() || meshNode >= scene.m_nodes.size() )
        return 0;
    const CORE::CString meshName = exports[ staticMeshExport ].objectName;

    // the body setup is a sub object of the mesh; the property of the mesh names it too
    Int32 bodyExport = FindChildExport( package, staticMeshExport, "BodySetup" );
    if ( bodyExport < 0 )
    {
        CUnrealExportPropertyCache cache;
        const CORE::CDataNode* root = cache.Get( package, (Int32) staticMeshExport );
        if ( GUCEF_NULL != root )
        {
            const Int32 index = CUnrealObjectProperties( *root ).GetInt32( "BodySetup", 0 );
            if ( index > 0 && CUnrealPackageIndex( index ).ToExportIndex() < exports.size() )
                bodyExport = (Int32) CUnrealPackageIndex( index ).ToExportIndex();
        }
    }
    if ( bodyExport < 0 )
        return 0;

    CUnrealBodySetupReader reader;
    CUnrealBodySetup body;
    if ( !reader.Read( package, (UInt32) bodyExport, body ) )
    {
        report.AddWarning( SourceName, meshName, "The collision of the mesh cannot be read: " + reader.GetError() );
        return 0;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( SourceName, meshName, reader.GetNotes()[ n ] );

    SCounts counts;
    AddBodyShapes( body, meshName, meshNode, resolver, scene, report, counts );

    // the complex collision (the render triangles) stands in for the simple one
    if ( 3 == body.collisionTraceFlag )
    {
        const Int32 renderMesh = MeshOfNode( scene, meshNode );
        if ( renderMesh >= 0 )
        {
            ASSETCONVERTER::CAssetCollider collider;
            collider.name = meshName + "_complex";
            collider.shape = ASSETCONVERTER::COLLIDERSHAPE_TRIMESH;
            collider.meshIndex = renderMesh;
            collider.physicalMaterial = CUnrealPhysicalMaterialReader::AddReferenced( body.physMaterial, resolver, scene, report );
            scene.m_nodes[ meshNode ].colliders.push_back( collider );
            ++counts.trimesh;
        }
    }

    if ( !body.collisionProfile.IsNULLOrEmpty() )
        scene.m_nodes[ meshNode ].extras.FindOrAddChild( "collision", GUCEF_DATATYPE_OBJECT )->SetAttribute( CORE::CString( "profile" ), CORE::CVariant( body.collisionProfile ) );
    if ( counts.Total() > 0 )
        report.AddInfo( SourceName, meshName, DescribeCounts( counts ) + " from the simple collision" );
    return counts.Total();
}

/*-------------------------------------------------------------------------*/

/** Adds the colliders of the bodies of the physics asset 'assetName' of the package to the bone nodes below rootNode; 'colliderNodes' receives the nodes that got colliders */
static UInt32
AddPhysicsAssetBodies( CUnrealPackage& physicsPackage, const CORE::CString& assetName, const CORE::CString& ownerName, const CUnrealObjectPathResolver& resolver, UInt32 rootNode,
                       ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, GUCEF::vector< UInt32 >* colliderNodes )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = physicsPackage.GetExports();
    Int32 assetExport = -1;
    for ( size_t i=0; i<exports.size(); ++i )
    {
        if ( physicsPackage.GetClassName( exports[ i ] ) != "PhysicsAsset" )
            continue;
        if ( assetExport < 0 || exports[ i ].objectName == assetName )
            assetExport = (Int32) i;
    }
    if ( assetExport < 0 )
    {
        report.AddWarning( SourceName, ownerName, "The package of the physics asset holds no physics asset: the colliders of the skeleton are left out" );
        return 0;
    }

    CUnrealExportPropertyCache assetCache;
    const CORE::CDataNode* assetProperties = assetCache.Get( physicsPackage, assetExport );
    if ( GUCEF_NULL == assetProperties )
    {
        report.AddWarning( SourceName, ownerName, "The physics asset cannot be read: " + assetCache.GetError() );
        return 0;
    }
    const CUnrealObjectProperties assetView( *assetProperties );

    // the bodies: the array of the releases from UE 4.13, else the exports of the class
    GUCEF::vector< UInt32 > bodyExports;
    CollectExportRefs( assetView, "SkeletalBodySetups", (UInt32) exports.size(), bodyExports );
    if ( bodyExports.empty() )
        CollectExportRefs( assetView, "BodySetup", (UInt32) exports.size(), bodyExports );
    if ( bodyExports.empty() )
    {
        for ( size_t i=0; i<exports.size(); ++i )
            if ( physicsPackage.GetClassName( exports[ i ] ) == "SkeletalBodySetup" )
                bodyExports.push_back( (UInt32) i );
    }

    SCounts counts;
    UInt32 bonesWithBodies = 0;
    CORE::CString missing;
    UInt32 missingCount = 0;
    GUCEF::vector< CORE::CString > bodyBones;
    for ( size_t b=0; b<bodyExports.size(); ++b )
    {
        CUnrealBodySetupReader reader;
        CUnrealBodySetup body;
        if ( !reader.Read( physicsPackage, bodyExports[ b ], body ) )
        {
            report.AddWarning( SourceName, ownerName, "A body of the physics asset cannot be read: " + reader.GetError() );
            bodyBones.push_back( CORE::CString() );
            continue;
        }
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            report.AddInfo( SourceName, ownerName, reader.GetNotes()[ n ] );
        bodyBones.push_back( body.boneName );
        const Int32 target = FindNodeByName( scene, rootNode, body.boneName );
        if ( target < 0 )
        {
            ++missingCount;
            missing += ( missing.IsNULLOrEmpty() ? "" : ", " ) + body.boneName;
            continue;
        }
        const UInt32 before = counts.Total();
        AddBodyShapes( body, body.boneName, (UInt32) target, resolver, scene, report, counts );
        if ( counts.Total() > before )
        {
            ++bonesWithBodies;
            if ( GUCEF_NULL != colliderNodes && std::find( colliderNodes->begin(), colliderNodes->end(), (UInt32) target ) == colliderNodes->end() )
                colliderNodes->push_back( (UInt32) target );
        }
        if ( !body.collisionProfile.IsNULLOrEmpty() )
            scene.m_nodes[ (size_t) target ].extras.FindOrAddChild( "collision", GUCEF_DATATYPE_OBJECT )->SetAttribute( CORE::CString( "profile" ), CORE::CVariant( body.collisionProfile ) );
        if ( body.physicsType > 0 )
            scene.m_nodes[ (size_t) target ].extras.FindOrAddChild( "collision", GUCEF_DATATYPE_OBJECT )->SetAttribute( CORE::CString( "physicsType" ), CORE::CVariant( body.physicsType ) );
    }
    if ( missingCount > 0 )
        report.AddWarning( SourceName, ownerName, CORE::UInt32ToString( missingCount ) + " bodies of the physics asset name bones that the mesh does not have: " + missing );

    // the constraints stay in the extras: the intermediate has no joint type
    UInt32 constraints = 0;
    UInt32 unplaced = 0;
    GUCEF::vector< UInt32 > constraintExports;
    CollectExportRefs( assetView, "ConstraintSetup", (UInt32) exports.size(), constraintExports );
    for ( size_t c=0; c<constraintExports.size(); ++c )
    {
        const CORE::CDataNode* constraintProperties = assetCache.Get( physicsPackage, (Int32) constraintExports[ c ] );
        if ( GUCEF_NULL == constraintProperties )
            continue;
        bool placed = false;
        if ( AddConstraint( CUnrealObjectProperties( *constraintProperties ), scene, rootNode, placed ) )
        {
            if ( placed )
                ++constraints;
            else
                ++unplaced;
        }
    }
    if ( unplaced > 0 )
        report.AddWarning( SourceName, ownerName, CORE::UInt32ToString( unplaced ) + " constraints of the physics asset name child bones that the mesh does not have" );

    GUCEF::vector< Int32 > disabled;
    if ( ReadCollisionDisableTable( physicsPackage, (UInt32) assetExport, disabled ) && !disabled.empty() )
    {
        CORE::CDataNode* table = scene.m_nodes[ rootNode ].extras.FindOrAddChild( "physicsCollisionDisabled", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i+1<disabled.size(); i+=2 )
        {
            if ( disabled[ i ] < 0 || disabled[ i + 1 ] < 0 || (size_t) disabled[ i ] >= bodyBones.size() || (size_t) disabled[ i + 1 ] >= bodyBones.size() )
                continue;
            CORE::CDataNode* pair = table->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            pair->SetAttribute( CORE::CString( "boneA" ), CORE::CVariant( bodyBones[ (size_t) disabled[ i ] ] ) );
            pair->SetAttribute( CORE::CString( "boneB" ), CORE::CVariant( bodyBones[ (size_t) disabled[ i + 1 ] ] ) );
        }
    }

    if ( counts.Total() > 0 || constraints > 0 )
    {
        CORE::CString text = DescribeCounts( counts ) + " on " + CORE::UInt32ToString( bonesWithBodies ) + " bones from the physics asset";
        if ( constraints > 0 )
            text += "; " + CORE::UInt32ToString( constraints ) + " constraints kept in the node extras, no joint type in the intermediate";
        report.AddInfo( SourceName, ownerName, text );
    }
    return counts.Total();
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealCollisionConverter::AddPhysicsAssetColliders( CUnrealPackage& meshPackage, UInt32 skeletalMeshExport, const CUnrealObjectPathResolver& resolver, UInt32 meshRootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& meshExports = meshPackage.GetExports();
    if ( skeletalMeshExport >= meshExports.size() || meshRootNode >= scene.m_nodes.size() )
        return 0;
    const CORE::CString meshName = meshExports[ skeletalMeshExport ].objectName;

    CUnrealExportPropertyCache meshCache;
    const CORE::CDataNode* meshProperties = meshCache.Get( meshPackage, (Int32) skeletalMeshExport );
    if ( GUCEF_NULL == meshProperties )
        return 0;
    const CUnrealObjectProperties meshView( *meshProperties );
    const Int32 reference = meshView.GetInt32( "PhysicsAsset", 0 );
    if ( 0 == reference )
        return 0;

    // the physics asset is a package of its own, or an export of the package of the mesh
    CUnrealPackage assetPackage;
    CUnrealPackage* physicsPackage = GUCEF_NULL;
    CORE::CString assetName;
    if ( reference > 0 )
    {
        physicsPackage = &meshPackage;
        if ( CUnrealPackageIndex( reference ).ToExportIndex() < meshExports.size() )
            assetName = meshExports[ CUnrealPackageIndex( reference ).ToExportIndex() ].objectName;
    }
    else
    {
        const CORE::CString objectPath = meshView.GetString( "PhysicsAsset" );
        CORE::CString vfsPath;
        if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
        {
            report.AddWarning( SourceName, meshName, "The physics asset " + objectPath + " is not in the pack: the colliders of the skeleton are left out" );
            return 0;
        }
        if ( !assetPackage.Open( vfsPath ) )
        {
            report.AddWarning( SourceName, meshName, "The physics asset " + objectPath + " cannot be opened: " + assetPackage.GetError() );
            return 0;
        }
        physicsPackage = &assetPackage;
        const Int32 dot = objectPath.HasChar( '.' );
        assetName = dot >= 0 ? objectPath.SubstrToIndex( (UInt32) dot + 1, false ) : CORE::CString();
    }

    return AddPhysicsAssetBodies( *physicsPackage, assetName, meshName, resolver, meshRootNode, scene, report, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealCollisionConverter::AddPhysicsAssetCollidersOfPath( const CORE::CString& objectPath, const CORE::CString& ownerName, const CUnrealObjectPathResolver& resolver, UInt32 rootNode,
                                                           ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, GUCEF::vector< UInt32 >& colliderNodes )
{GUCEF_TRACE;

    colliderNodes.clear();
    if ( objectPath.IsNULLOrEmpty() || rootNode >= scene.m_nodes.size() )
        return 0;
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        report.AddWarning( SourceName, ownerName, "The physics asset " + objectPath + " is not in the pack: its colliders are left out" );
        return 0;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddWarning( SourceName, ownerName, "The physics asset " + objectPath + " cannot be opened: " + package.GetError() );
        return 0;
    }
    const Int32 dot = objectPath.HasChar( '.' );
    const CORE::CString assetName = dot >= 0 ? objectPath.SubstrToIndex( (UInt32) dot + 1, false ) : CORE::CString();
    return AddPhysicsAssetBodies( package, assetName, ownerName, resolver, rootNode, scene, report, &colliderNodes );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealCollisionConverter::AddShape( const CUnrealBodySetup::SShape& shape, const CORE::CString& ownerName, UInt32 node, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( node >= scene.m_nodes.size() || 0 == shape.collisionEnabled )
        return -1;

    ASSETCONVERTER::CAssetCollider collider;
    const UInt32 position = (UInt32) scene.m_nodes[ node ].colliders.size();
    collider.trigger = 1 == shape.collisionEnabled;
    collider.transform.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) shape.center[ 0 ], (Float32) shape.center[ 1 ], (Float32) shape.center[ 2 ] );
    Float64 quat[ 4 ] = { shape.quat[ 0 ], shape.quat[ 1 ], shape.quat[ 2 ], shape.quat[ 3 ] };

    switch ( shape.kind )
    {
        case CUnrealBodySetup::SHAPE_SPHERE:
        {
            collider.name = ownerName + "_sphere" + CORE::UInt32ToString( position );
            collider.shape = ASSETCONVERTER::COLLIDERSHAPE_SPHERE;
            collider.radius = (Float32) shape.radius;
            break;
        }
        case CUnrealBodySetup::SHAPE_BOX:
        {
            collider.name = ownerName + "_box" + CORE::UInt32ToString( position );
            collider.shape = ASSETCONVERTER::COLLIDERSHAPE_BOX;
            for ( UInt32 a=0; a<3; ++a )
                collider.halfExtents[ a ] = (Float32) shape.halfExtents[ a ];
            break;
        }
        case CUnrealBodySetup::SHAPE_CAPSULE:
        case CUnrealBodySetup::SHAPE_TAPEREDCAPSULE:
        {
            Float64 radius = shape.radius;
            if ( CUnrealBodySetup::SHAPE_TAPEREDCAPSULE == shape.kind )
            {
                if ( shape.radius1 > radius )
                    radius = shape.radius1;
                report.AddApproximation( SourceName, ownerName, "a tapered capsule is a capsule of its larger radius" );
            }
            collider.name = ownerName + "_capsule" + CORE::UInt32ToString( position );
            collider.shape = ASSETCONVERTER::COLLIDERSHAPE_CAPSULE;
            collider.radius = (Float32) radius;
            collider.height = (Float32) ( shape.length + 2.0 * radius );

            // the capsule of the intermediate runs along its local Y, the one of Unreal along Z: a quarter turn about X turns Y onto Z
            const Float64 half = 0.70710678118654752440;
            const Float64 quarterTurnX[ 4 ] = { half, 0.0, 0.0, half };
            CUnrealTransformMath::QuatMultiply( shape.quat, quarterTurnX, quat );
            break;
        }
        case CUnrealBodySetup::SHAPE_CONVEX:
        {
            if ( shape.vertices.size() < 12 && shape.indices.empty() )
            {
                report.AddWarning( SourceName, ownerName, "A convex collision element has fewer than four vertices: it is left out" );
                return -1;
            }

            // the vertices in the frame of the node: scale, rotation, translation of the element
            const UInt32 vertexCount = (UInt32) ( shape.vertices.size() / 3 );
            GUCEF::vector< MATH::TFloat32Point3D > points;
            points.reserve( vertexCount );
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                const Float64 scaled[ 3 ] = { shape.vertices[ 3 * v ] * shape.convexScale[ 0 ], shape.vertices[ 3 * v + 1 ] * shape.convexScale[ 1 ], shape.vertices[ 3 * v + 2 ] * shape.convexScale[ 2 ] };
                Float64 rotated[ 3 ];
                RotateVector( shape.convexQuat, scaled, rotated );
                points.push_back( MATH::TFloat32Point3D( (Float32) ( rotated[ 0 ] + shape.convexTranslation[ 0 ] ), (Float32) ( rotated[ 1 ] + shape.convexTranslation[ 1 ] ), (Float32) ( rotated[ 2 ] + shape.convexTranslation[ 2 ] ) ) );
            }

            ASSETCONVERTER::CAssetMesh mesh;
            mesh.name = ownerName + "_UCX_" + CORE::UInt32ToString( position );
            ASSETCONVERTER::CAssetSubMesh subMesh;
            bool indexed = shape.indices.size() >= 3 && 0 == shape.indices.size() % 3;
            for ( size_t i=0; indexed && i<shape.indices.size(); ++i )
                indexed = shape.indices[ i ] < vertexCount;
            if ( indexed )
            {
                for ( size_t v=0; v<points.size(); ++v )
                {
                    subMesh.m_positions.push_back( points[ v ].x );
                    subMesh.m_positions.push_back( points[ v ].y );
                    subMesh.m_positions.push_back( points[ v ].z );
                }
                subMesh.m_indices = shape.indices;
            }
            else
            {
                if ( !shape.indices.empty() )
                    report.AddApproximation( SourceName, ownerName, "the index data of a convex collision element does not fit its vertices: the hull of the vertices is used" );
                GEOMETRY::CTQuickHull3D< Float32 > quickHull;
                if ( points.empty() || GEOMETRY::QUICKHULL_OK != quickHull.Build( &points[ 0 ], (UInt32) points.size() ) || !quickHull.GetHull().HasFaces() )
                {
                    report.AddWarning( SourceName, ownerName, "The hull of a convex collision element cannot be computed: the element is left out" );
                    return -1;
                }
                if ( shape.indices.empty() )
                    report.AddApproximation( SourceName, ownerName, "a convex collision element without index data: its hull is computed from the vertices" );
                const GEOMETRY::CTConvexHull3D< Float32 >& hull = quickHull.GetHull();
                for ( UInt32 v=0; v<hull.GetVertexCount(); ++v )
                {
                    subMesh.m_positions.push_back( hull.GetVertex( v ).x );
                    subMesh.m_positions.push_back( hull.GetVertex( v ).y );
                    subMesh.m_positions.push_back( hull.GetVertex( v ).z );
                }
                for ( UInt32 f=0; f<hull.GetFaceCount(); ++f )
                {
                    const UInt32 corners = hull.GetFaceVertexCount( f );
                    for ( UInt32 c=1; c+1<corners; ++c )
                    {
                        subMesh.m_indices.push_back( hull.GetFaceVertexIndex( f, 0 ) );
                        subMesh.m_indices.push_back( hull.GetFaceVertexIndex( f, c ) );
                        subMesh.m_indices.push_back( hull.GetFaceVertexIndex( f, c + 1 ) );
                    }
                }
            }
            mesh.subMeshes.push_back( subMesh );
            scene.m_meshes.push_back( mesh );
            collider.name = mesh.name;
            collider.shape = ASSETCONVERTER::COLLIDERSHAPE_CONVEX;
            collider.meshIndex = (Int32) scene.m_meshes.size() - 1;
            collider.transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, 0.0f );
            break;
        }
        default:
            return -1;
    }

    if ( CUnrealBodySetup::SHAPE_CONVEX != shape.kind )
        collider.transform.rotation = MATH::TFloat32Quaternion::FromXYZW( (Float32) quat[ 0 ], (Float32) quat[ 1 ], (Float32) quat[ 2 ], (Float32) quat[ 3 ] ).Normalized();
    scene.m_nodes[ node ].colliders.push_back( collider );
    return (Int32) position;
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
