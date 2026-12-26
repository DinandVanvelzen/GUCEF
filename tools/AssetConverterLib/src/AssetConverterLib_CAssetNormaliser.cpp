/*
 *  AssetConverterLib: brings an imported asset into the conventions of the intermediate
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

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H
#include "AssetConverterLib_CAssetMorphWeightBinder.h"
#define ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H
#endif /* ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H ? */

#include "AssetConverterLib_CAssetNormaliser.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The signed permutation of a conversion with the unit scale: v' = scale * P v */
struct SConversion
{
    Float32 p[ 9 ];         /**< column-major */
    Float32 scale;
    Float32 determinant;    /**< +1, or -1 for a mirror */

    void Apply( Float32* v, Float32 factor ) const
    {
        const Float32 x = v[ 0 ], y = v[ 1 ], z = v[ 2 ];
        for ( UInt32 r=0; r<3; ++r )
            v[ r ] = factor * ( p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z );
    }

    void ApplyAbs( Float32* v ) const
    {
        const Float32 x = v[ 0 ], y = v[ 1 ], z = v[ 2 ];
        for ( UInt32 r=0; r<3; ++r )
            v[ r ] = ( p[ r ] != 0.0f ? x : 0.0f ) + ( p[ 3 + r ] != 0.0f ? y : 0.0f ) + ( p[ 6 + r ] != 0.0f ? z : 0.0f );
    }

    /** A rotation q = (v, w) of the source as rotation of the target: P R P^T is (det(P) P v, w); linear, so also for spline tangents */
    void ApplyRotation( Float32* q ) const
    {
        Apply( q, determinant );
    }

    void ApplyStream( GUCEF::vector< Float32 >& values, UInt32 stride, Float32 factor ) const
    {
        for ( size_t i=0; i+2<values.size(); i+=stride )
            Apply( &values[ i ], factor );
    }
};

SConversion
MakeConversion( const MATH::CCoordinateSystem& source, const MATH::CCoordinateSystem& target )
{
    SConversion conversion;
    Int32 permutation[ 9 ];
    source.GetConversionPermutation( target, permutation );
    for ( UInt32 i=0; i<9; ++i )
        conversion.p[ i ] = (Float32) permutation[ i ];
    conversion.scale = (Float32) source.GetConversionScale( target );
    conversion.determinant = source.ConversionFlipsWinding( target ) ? -1.0f : 1.0f;
    return conversion;
}

/** The numbers of the array member 'name' of 'node'; false when it does not hold exactly 'count' */
bool
ReadNumberList( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list || count != list->GetNrOfDirectChildNodes() )
        return false;
    UInt32 n = 0;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        values[ n++ ] = entry->GetValue().AsFloat32( 0.0f );
    return true;
}

void
WriteNumberList( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{
    CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return;
    UInt32 n = 0;
    for ( CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry && n < count; entry = entry->GetNext() )
        entry->SetValue( CORE::CVariant( values[ n++ ] ) );
}

/**
 *  The retarget sources of the rig facts hold the local transform of bones in the pose of a source: converted like the local
 *  transform of a node, so that the pose and the nodes stay in the same frame and unit.
 */
void
ConvertRetargetSources( CORE::CDataNode& rig, const MATH::CCoordinateSystem& source, const MATH::CCoordinateSystem& target )
{
    CORE::CDataNode* sources = rig.FindChild( "retargetSources" );
    if ( GUCEF_NULL == sources )
        return;
    for ( CORE::CDataNode* list = sources->GetFirstChild(); GUCEF_NULL != list; list = list->GetNext() )
    {
        for ( CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            Float32 t[ 3 ];
            Float32 q[ 4 ];
            if ( !ReadNumberList( *entry, "translation", t, 3 ) || !ReadNumberList( *entry, "rotation", q, 4 ) )
                continue;
            const MATH::TFloat32Transform3D local( MATH::TFloat32Vector3D( t[ 0 ], t[ 1 ], t[ 2 ] ), MATH::TFloat32Quaternion::FromXYZW( q[ 0 ], q[ 1 ], q[ 2 ], q[ 3 ] ), MATH::TFloat32Vector3D::One() );
            const MATH::TFloat32Transform3D converted = source.ConvertTransform( target, local );
            const Float32 t2[ 3 ] = { converted.position.x, converted.position.y, converted.position.z };
            const Float32 q2[ 4 ] = { converted.rotation.x, converted.rotation.y, converted.rotation.z, converted.rotation.w };
            WriteNumberList( *entry, "translation", t2, 3 );
            WriteNumberList( *entry, "rotation", q2, 4 );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAssetNormaliser::ConvertCoordinateSystem( CAssetScene& scene, const MATH::CCoordinateSystem& source, const MATH::CCoordinateSystem& target )
{GUCEF_TRACE;

    const SConversion conversion = MakeConversion( source, target );
    const bool mirrored = conversion.determinant < 0.0f;

    // the hierarchy: every local transform re-expressed, which keeps the hierarchy consistent
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        CAssetNode& node = scene.m_nodes[ n ];
        node.transform = source.ConvertTransform( target, node.transform );

        // colliders: the frame of a primitive moves along, its shape scales; a mirror is taken by the symmetry of the
        // shape (a flip of its X axis), so its frame stays a rotation
        for ( size_t c=0; c<node.colliders.size(); ++c )
        {
            CAssetCollider& collider = node.colliders[ c ];
            if ( collider.IsMeshShape() )
            {
                collider.transform = source.ConvertTransform( target, collider.transform );
                continue;
            }
            Float32 position[ 3 ] = { collider.transform.position.x, collider.transform.position.y, collider.transform.position.z };
            conversion.Apply( position, conversion.scale );
            collider.transform.position = MATH::TFloat32Transform3D::TPositionVector( position[ 0 ], position[ 1 ], position[ 2 ] );
            const MATH::TFloat32Matrix3D p = MATH::TFloat32Matrix3D::FromColumnMajor( conversion.p );
            const Float32 flipValues[ 9 ] = { mirrored ? -1.0f : 1.0f, 0.0f, 0.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f };
            const MATH::TFloat32Matrix3D flip = MATH::TFloat32Matrix3D::FromColumnMajor( flipValues );
            const MATH::TFloat32Matrix3D rotation = p * collider.transform.rotation.ToRotationMatrix3D() * flip;
            collider.transform.rotation = rotation.ToQuaternion().Normalized();
            for ( UInt32 i=0; i<3; ++i )
                collider.halfExtents[ i ] *= conversion.scale;
            collider.radius *= conversion.scale;
            collider.height *= conversion.scale;
        }
    }

    // the sockets: relative to their node, converted like the local transform of a child node
    for ( size_t k=0; k<scene.m_sockets.size(); ++k )
        scene.m_sockets[ k ].SetTransform( source.ConvertTransform( target, scene.m_sockets[ k ].GetTransform() ) );

    // the poses of the retarget sources
    ConvertRetargetSources( scene.m_rig, source, target );

    // the rig documents: the reference transforms and offsets of IK rigs and retargeters; a document that cannot be read is marked
    // and reported by Normalise()
    for ( size_t r=0; r<scene.m_rigDocuments.size(); ++r )
    {
        CORE::CString problem;
        if ( !scene.m_rigDocuments[ r ].ConvertSpace( conversion.p, conversion.scale, conversion.determinant, problem ) )
            scene.m_rigDocuments[ r ].document.SetAttribute( "spaceConversionIncomplete", CORE::CVariant( problem ) );
    }

    // the geometry
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
            conversion.ApplyStream( subMesh.m_positions, 3, conversion.scale );
            conversion.ApplyStream( subMesh.m_normals, 3, 1.0f );
            for ( size_t t=0; t+3<subMesh.m_tangents.size(); t+=4 )
            {
                conversion.Apply( &subMesh.m_tangents[ t ], 1.0f );
                subMesh.m_tangents[ t+3 ] *= conversion.determinant;
            }
            for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
            {
                conversion.ApplyStream( subMesh.m_morphTargets[ t ].positionDeltas, 3, conversion.scale );
                conversion.ApplyStream( subMesh.m_morphTargets[ t ].normalDeltas, 3, 1.0f );
                conversion.ApplyStream( subMesh.m_morphTargets[ t ].tangentDeltas, 3, 1.0f );
            }
            if ( mirrored )
                subMesh.ReverseWinding();
        }
    }

    // the skins: B' = C B C^-1 for the bind matrices, so also for their inverses
    const MATH::TFloat32Matrix4D toTarget = source.GetConversionMatrix4To< Float32 >( target );
    const MATH::TFloat32Matrix4D toSource = target.GetConversionMatrix4To< Float32 >( source );
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
        for ( size_t j=0; j<scene.m_skins[ s ].inverseBindMatrices.size(); ++j )
            scene.m_skins[ s ].inverseBindMatrices[ j ] = toTarget * scene.m_skins[ s ].inverseBindMatrices[ j ] * toSource;

    // the animations: the keys as the node transforms (also the tangents of cubic splines, the conversion is linear)
    for ( size_t a=0; a<scene.m_animations.size(); ++a )
    {
        for ( size_t c=0; c<scene.m_animations[ a ].channels.size(); ++c )
        {
            CAssetAnimationChannel& channel = scene.m_animations[ a ].channels[ c ];
            switch ( channel.path )
            {
                case ANIMATIONPATH_TRANSLATION:
                    conversion.ApplyStream( channel.values, 3, conversion.scale );
                    break;
                case ANIMATIONPATH_ROTATION:
                    for ( size_t k=0; k+3<channel.values.size(); k+=4 )
                        conversion.ApplyRotation( &channel.values[ k ] );
                    break;
                case ANIMATIONPATH_SCALE:
                    for ( size_t k=0; k+2<channel.values.size(); k+=3 )
                        conversion.ApplyAbs( &channel.values[ k ] );
                    break;
                default:
                    break;
            }
        }
    }

    // ranges and source sizes of lights are distances
    for ( size_t l=0; l<scene.m_lights.size(); ++l )
        scene.m_lights[ l ].ScaleDistances( conversion.scale );

    // the clip distances, orthographic width and focus distance of cameras are distances
    for ( size_t c=0; c<scene.m_cameras.size(); ++c )
        scene.m_cameras[ c ].ScaleDistances( conversion.scale );

    // the focus distance tracks of sequences are distances
    for ( size_t q=0; q<scene.m_sequences.size(); ++q )
        scene.m_sequences[ q ].ScaleDistances( conversion.scale );

    // particle systems: their vectors, shape and distances
    for ( size_t p=0; p<scene.m_particleSystems.size(); ++p )
        scene.m_particleSystems[ p ].ConvertSpace( conversion.p, conversion.scale, conversion.determinant );

    // gas simulations: their grid, axes, lengths and accelerations
    for ( size_t g=0; g<scene.m_gasSimulations.size(); ++g )
        scene.m_gasSimulations[ g ].ConvertSpace( conversion.p, conversion.scale );

    // terrains: their axes, spacing, heights and the repeat lengths of the layers
    for ( size_t t=0; t<scene.m_terrains.size(); ++t )
        scene.m_terrains[ t ].ConvertSpace( conversion.p, conversion.scale );

    // foliage: the lengths and densities of the placement rules, the transforms and distances of the instance batches
    for ( size_t f=0; f<scene.m_foliageTypes.size(); ++f )
        scene.m_foliageTypes[ f ].ConvertSpace( conversion.scale );
    for ( size_t g=0; g<scene.m_grassTypes.size(); ++g )
        scene.m_grassTypes[ g ].ConvertSpace( conversion.scale );
    for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
        scene.m_instanceBatches[ b ].ConvertSpace( conversion.p, conversion.scale, conversion.determinant );

    // decals and look volumes: their sizes and distances are lengths along the semantic axes of their node; the sky and
    // the fog of the environment are in metres already
    for ( size_t d=0; d<scene.m_decals.size(); ++d )
        scene.m_decals[ d ].ScaleDistances( conversion.scale );
    for ( size_t v=0; v<scene.m_lookVolumes.size(); ++v )
        scene.m_lookVolumes[ v ].ScaleDistances( conversion.scale );

    // runtime virtual texture volumes: their sizes are lengths along the local axes of their node
    for ( size_t v=0; v<scene.m_runtimeVirtualTextureVolumes.size(); ++v )
        scene.m_runtimeVirtualTextureVolumes[ v ].ConvertSpace( conversion.p, conversion.scale );

    // cloth simulations, hair and facial rigs: positions, widths and distances scale and swizzle with the axes; the
    // coordinates that are not lengths (root UVs, barycentrics, the weights) stay. A rig that cannot be converted
    // completely is marked in its extras and reported by Normalise()
    for ( size_t c=0; c<scene.m_cloths.size(); ++c )
        scene.m_cloths[ c ].ConvertSpace( conversion.p, conversion.scale, conversion.determinant );
    for ( size_t g=0; g<scene.m_grooms.size(); ++g )
        scene.m_grooms[ g ].ConvertSpace( conversion.p, conversion.scale );
    for ( size_t r=0; r<scene.m_rigLogics.size(); ++r )
        scene.m_rigLogics[ r ].ConvertSpace( conversion.p, conversion.scale, conversion.determinant );

    // baked lighting: the volumes, positions and distances of reflection probes and probe fields; the coefficients of the
    // probes stay in the axes that their field names, the uv scale and bias of the lightmap bindings are not lengths
    scene.m_bakedLighting.ConvertSpace( conversion.p, conversion.scale );

    // audio effects: every distance of the graph (attenuation nodes, distance crossfades), and the attenuation of the
    // definition when it plays in the world. A 2D effect has the attenuation of the defaults, which is in meters
    // already and does not apply
    for ( size_t a=0; a<scene.m_audioEffects.size(); ++a )
    {
        AUDIO::CAudioFxDefinition& definition = scene.m_audioEffects[ a ].definition;
        const AUDIO::SAudioFxAttenuation unscaled = definition.attenuation;
        definition.ScaleDistances( conversion.scale );
        if ( !definition.spatial )
            definition.attenuation = unscaled;
    }
    for ( size_t e=0; e<scene.m_soundEmitters.size(); ++e )
        if ( scene.m_soundEmitters[ e ].overrideAttenuation )
            scene.m_soundEmitters[ e ].attenuation.ScaleDistances( conversion.scale );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetNormaliser::FlipNormalMapGreen( CAssetScene& scene )
{GUCEF_TRACE;

    GUCEF::set< Int32 > normalMaps;
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
    {
        const Int32 textures[ 2 ] = { scene.m_materials[ m ].m_normalTexture.textureIndex, scene.m_materials[ m ].m_normalisedNormalTexture.textureIndex };
        for ( UInt32 t=0; t<2; ++t )
            if ( textures[ t ] >= 0 && (size_t) textures[ t ] < scene.m_textures.size() )
                normalMaps.insert( textures[ t ] );
    }
    GUCEF::set< Int32 >::const_iterator i = normalMaps.begin();
    while ( i != normalMaps.end() )
    {
        scene.m_textures[ *i ].AddGreenFlip();
        ++i;
    }
    return (UInt32) normalMaps.size();
}

/*-------------------------------------------------------------------------*/

bool
CAssetNormaliser::Normalise( CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    static const CORE::CString source = "Normalisation";
    MATH::CCoordinateSystem system = scene.m_coordinateSystem;

    const CORE::CString systemText = scene.m_settings.GetAttributeValueOrChildValueByName( "coordinateSystem" ).AsString();
    if ( !systemText.IsNULLOrEmpty() )
    {
        MATH::CCoordinateSystem overridden;
        if ( overridden.FromString( systemText ) )
            system = overridden;
        else
            report.AddWarning( source, "coordinateSystem", "the setting \"" + systemText + "\" is not a coordinate system such as (+X, +Y, -Z, 1); the one of the importer is used" );
    }
    const Float64 unitsPerMetre = scene.m_settings.GetAttributeValueOrChildValueByName( "unitsPerMetre" ).AsFloat64( 0.0 );
    if ( unitsPerMetre > 0.0 )
        system = MATH::CCoordinateSystem( system.GetRightAxis(), system.GetUpAxis(), system.GetForwardAxis(), unitsPerMetre );
    if ( !system.IsValid() )
    {
        report.AddError( source, "coordinateSystem", "the coordinate system of the source is not valid: " + system.ToString() );
        return false;
    }

    const MATH::CCoordinateSystem target = MATH::CCoordinateSystem::GucefDefault();
    const bool mirrored = system.ConversionFlipsWinding( target );
    scene.m_normalisation.SetAttribute( "from", system.ToString() );
    scene.m_normalisation.SetAttribute( "to", target.ToString() );
    scene.m_normalisation.SetAttribute( "scale", CORE::CVariant( (Float64) system.GetConversionScale( target ) ) );
    scene.m_normalisation.SetAttribute( "mirrored", mirrored );
    if ( system != target )
    {
        ConvertCoordinateSystem( scene, system, target );
        report.AddInfo( source, "coordinateSystem", "converted from " + system.ToString() + " to " + target.ToString() + ( mirrored ? ", mirrored: winding reversed" : "" ) );
    }
    scene.m_coordinateSystem = target;

    for ( size_t r=0; r<scene.m_rigLogics.size(); ++r )
        if ( scene.m_rigLogics[ r ].extras.GetAttributeValueOrChildValueByName( "spaceConversionIncomplete" ).AsBool( false ) )
            report.AddWarning( source, "rigLogics", "rig logic \"" + scene.m_rigLogics[ r ].name + "\": joint outputs split over groups were not converted to the axes of " + target.ToString() );

    for ( size_t d=0; d<scene.m_rigDocuments.size(); ++d )
    {
        const CORE::CString incomplete = scene.m_rigDocuments[ d ].document.GetAttributeValue( "spaceConversionIncomplete" ).AsString( CORE::CString::Empty, true );
        if ( !incomplete.IsNULLOrEmpty() )
        {
            report.AddWarning( source, "rigDocuments", "rig document " + scene.m_rigDocuments[ d ].kind + " \"" + scene.m_rigDocuments[ d ].name + "\" was not converted to the axes and unit of " + target.ToString() + ": " + incomplete );
            scene.m_rigDocuments[ d ].document.DelAttribute( "spaceConversionIncomplete" );
        }
    }

    UInt32 flipped = 0;
    if ( NORMALMAPCONVENTION_DIRECTX == scene.m_normalMapConvention )
    {
        flipped = FlipNormalMapGreen( scene );
        scene.m_normalMapConvention = NORMALMAPCONVENTION_OPENGL;
        if ( flipped > 0 )
            report.AddInfo( source, "normal maps", "the green channel of " + CORE::UInt32ToString( flipped ) + " DirectX normal map(s) is flipped" );
    }
    scene.m_normalisation.SetAttribute( "normalMapsFlipped", flipped );

    CAssetMorphWeightBinder::Bind( scene, &report );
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
