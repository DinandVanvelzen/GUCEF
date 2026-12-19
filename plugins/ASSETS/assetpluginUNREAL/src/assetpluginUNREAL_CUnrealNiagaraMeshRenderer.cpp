/*
 *  assetpluginUNREAL: Niagara mesh renderers and mesh orientation modules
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

#include <cmath>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#include "assetpluginUNREAL_CUnrealNiagaraMeshRenderer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#include "assetpluginUNREAL_CUnrealObjectProperties.h"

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

typedef ASSETCONVERTER::CAssetParticleSystem TSystem;
typedef CUnrealNiagaraValue V;

static const Float32 PI = 3.14159265358979f;
static const Float32 TURN_DEGREES = 360.0f;

/** a * b for quaternions x, y, z, w */
void
Multiply( const Float32 a[ 4 ], const Float32 b[ 4 ], Float32 out[ 4 ] )
{
    out[ 0 ] = a[ 3 ] * b[ 0 ] + a[ 0 ] * b[ 3 ] + a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
    out[ 1 ] = a[ 3 ] * b[ 1 ] - a[ 0 ] * b[ 2 ] + a[ 1 ] * b[ 3 ] + a[ 2 ] * b[ 0 ];
    out[ 2 ] = a[ 3 ] * b[ 2 ] + a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ] + a[ 2 ] * b[ 3 ];
    out[ 3 ] = a[ 3 ] * b[ 3 ] - a[ 0 ] * b[ 0 ] - a[ 1 ] * b[ 1 ] - a[ 2 ] * b[ 2 ];
}

/** The shortest arc from one direction to another as a quaternion; the identity for (nearly) equal directions */
void
ArcQuaternion( const Float32 from[ 3 ], const Float32 to[ 3 ], Float32 out[ 4 ] )
{
    out[ 0 ] = out[ 1 ] = out[ 2 ] = 0.0f;
    out[ 3 ] = 1.0f;
    const Float32 lf = std::sqrt( from[ 0 ] * from[ 0 ] + from[ 1 ] * from[ 1 ] + from[ 2 ] * from[ 2 ] );
    const Float32 lt = std::sqrt( to[ 0 ] * to[ 0 ] + to[ 1 ] * to[ 1 ] + to[ 2 ] * to[ 2 ] );
    if ( lf < 1e-6f || lt < 1e-6f )
        return;
    const Float32 f[ 3 ] = { from[ 0 ] / lf, from[ 1 ] / lf, from[ 2 ] / lf };
    const Float32 t[ 3 ] = { to[ 0 ] / lt, to[ 1 ] / lt, to[ 2 ] / lt };
    const Float32 dot = f[ 0 ] * t[ 0 ] + f[ 1 ] * t[ 1 ] + f[ 2 ] * t[ 2 ];
    if ( dot > 0.999999f )
        return;
    Float32 axis[ 3 ] = { f[ 1 ] * t[ 2 ] - f[ 2 ] * t[ 1 ], f[ 2 ] * t[ 0 ] - f[ 0 ] * t[ 2 ], f[ 0 ] * t[ 1 ] - f[ 1 ] * t[ 0 ] };
    if ( dot < -0.999999f )
    {
        // opposite directions: a half turn about an axis normal to the direction
        const Float32 pick[ 3 ] = { std::fabs( f[ 0 ] ) < 0.9f ? 1.0f : 0.0f, std::fabs( f[ 0 ] ) < 0.9f ? 0.0f : 1.0f, 0.0f };
        axis[ 0 ] = f[ 1 ] * pick[ 2 ] - f[ 2 ] * pick[ 1 ];
        axis[ 1 ] = f[ 2 ] * pick[ 0 ] - f[ 0 ] * pick[ 2 ];
        axis[ 2 ] = f[ 0 ] * pick[ 1 ] - f[ 1 ] * pick[ 0 ];
        const Float32 l = std::sqrt( axis[ 0 ] * axis[ 0 ] + axis[ 1 ] * axis[ 1 ] + axis[ 2 ] * axis[ 2 ] );
        out[ 0 ] = axis[ 0 ] / l; out[ 1 ] = axis[ 1 ] / l; out[ 2 ] = axis[ 2 ] / l; out[ 3 ] = 0.0f;
        return;
    }
    // the half angle form: the axis of the cross product and 1 + dot, normalised
    const Float32 w = 1.0f + dot;
    const Float32 l = std::sqrt( axis[ 0 ] * axis[ 0 ] + axis[ 1 ] * axis[ 1 ] + axis[ 2 ] * axis[ 2 ] + w * w );
    out[ 0 ] = axis[ 0 ] / l; out[ 1 ] = axis[ 1 ] / l; out[ 2 ] = axis[ 2 ] / l; out[ 3 ] = w / l;
}

/** The template entry the mesh modules write into: meshes[ 0 ] without a mesh */
ASSETCONVERTER::CAssetParticleSystem::SMeshEntry&
GetTemplate( TSystem& out )
{
    if ( out.meshParticles.meshes.empty() )
        out.meshParticles.meshes.push_back( ASSETCONVERTER::CAssetParticleSystem::SMeshEntry() );
    return out.meshParticles.meshes[ 0 ];
}

/** Turns the template: the new rotation is applied after the one it has */
void
TurnTemplate( TSystem& out, const Float32 q[ 4 ] )
{
    ASSETCONVERTER::CAssetParticleSystem::SMeshEntry& entry = GetTemplate( out );
    Float32 turned[ 4 ];
    Multiply( q, entry.rotation, turned );
    for ( UInt32 i=0; i<4; ++i )
        entry.rotation[ i ] = turned[ i ];
}

/** Whether the value is the same for every particle and at every time */
bool
IsFixed( const V& value )
{
    return value.known && !value.IsRandom() && value.IsConstantOverTime();
}

/** The components of a value as a constant: the mean */
void
GetMean( const V& value, UInt32 count, Float32* out )
{
    for ( UInt32 c=0; c<count; ++c )
        out[ c ] = value.GetAverage( c < value.components ? c : value.components - 1 );
}

/** The name of the attribute a binding property of a renderer names, empty when none */
CORE::CString
BoundAttribute( const CUnrealObjectProperties& props, const char* binding )
{
    const CORE::CDataNode* node = props.Find( binding );
    const CORE::CDataNode* variable = GUCEF_NULL != node ? node->FindChild( "ParamMapVariable" ) : GUCEF_NULL;
    if ( GUCEF_NULL == variable )
        return CORE::CString::Empty;
    const CORE::CString name = variable->GetAttributeValue( "name" ).AsString();
    return "None" == name ? CORE::CString::Empty : name;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnrealNiagaraMeshRenderer::RotatorToQuaternion( Float32 pitch, Float32 yaw, Float32 roll, Float32 quaternion[ 4 ] )
{GUCEF_TRACE;

    const Float32 half = PI / 360.0f;
    const Float32 sp = std::sin( pitch * half ), cp = std::cos( pitch * half );
    const Float32 sy = std::sin( yaw * half ), cy = std::cos( yaw * half );
    const Float32 sr = std::sin( roll * half ), cr = std::cos( roll * half );
    quaternion[ 0 ] =  cr * sp * sy - sr * cp * cy;
    quaternion[ 1 ] = -cr * sp * cy - sr * cp * sy;
    quaternion[ 2 ] =  cr * cp * sy - sr * sp * cy;
    quaternion[ 3 ] =  cr * cp * cy + sr * sp * sy;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraMeshRenderer::ApplyScale( const CUnrealNiagaraValue& scale, bool uniform, ASSETCONVERTER::CAssetParticleSystem& out )
{GUCEF_TRACE;

    // the factor of the system is 1 (100 centimetres become one metre); the scale of the particles is in the mesh settings
    out.startSize3D = false;
    out.startSize = ASSETCONVERTER::CAssetParticleCurve( 100.0f );
    const UInt32 components = scale.components > 0 ? scale.components : 1;
    for ( UInt32 c=0; c<3; ++c )
    {
        const UInt32 source = c < components ? c : components - 1;
        Float32 low = scale.GetLow( 0, source );
        Float32 high = scale.GetHigh( 0, source );
        if ( low > high )
        {
            const Float32 swap = low;
            low = high;
            high = swap;
        }
        out.meshParticles.scaleMin[ c ] = low;
        out.meshParticles.scaleMax[ c ] = high;
    }
    out.meshParticles.scaleUniform = uniform || 1 == components;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraMeshRenderer::ApplyInitialOrientation( const CUnrealNiagaraValue* orientationVector, const CUnrealNiagaraValue* orientationAxis, const CUnrealNiagaraValue* rotation,
                                                     const CORE::CString& moduleName, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    bool aligned = false;
    if ( GUCEF_NULL != orientationVector )
    {
        if ( !IsFixed( *orientationVector ) )
            notes.push_back( moduleName + ".Orientation Vector depends on the particle or is random (" + ( orientationVector->note.IsNULLOrEmpty() ? CORE::CString( "not a fixed value" ) : orientationVector->note ) +
                             "): the meshes are not aligned to it" );
        else
        {
            Float32 target[ 3 ];
            GetMean( *orientationVector, 3, target );
            Float32 axis[ 3 ] = { 1.0f, 0.0f, 0.0f };
            if ( GUCEF_NULL != orientationAxis && IsFixed( *orientationAxis ) )
                GetMean( *orientationAxis, 3, axis );
            Float32 arc[ 4 ];
            ArcQuaternion( axis, target, arc );
            if ( std::fabs( arc[ 3 ] ) < 0.999999f )
            {
                TurnTemplate( out, arc );
                aligned = true;
            }
        }
    }
    if ( GUCEF_NULL != rotation && rotation->known )
    {
        const V turns = V::Combine( rotation->Resize( 3 ), V::Scalar( TURN_DEGREES ), V::OPERATION_MULTIPLY );
        out.startRotation3D = true;
        out.startRotationX = turns.ToCurve( 0 );
        out.startRotationY = turns.ToCurve( 1 );
        out.startRotation = turns.ToCurve( 2 );
        UInt32 axes = 0;
        for ( UInt32 c=0; c<3; ++c )
            if ( std::fabs( turns.GetLow( 0, c ) ) > 1e-4f || std::fabs( turns.GetHigh( 0, c ) ) > 1e-4f )
                ++axes;
        if ( axes > 1 )
            notes.push_back( moduleName + ".Rotation turns about more than one axis: the engine does not document the order of the three turns, the order of the particle systems (Z, X, Y) is used" );
        if ( aligned && axes > 0 )
            notes.push_back( moduleName + " aligns the mesh and turns it: the engine does not document which comes first, the alignment is applied to the mesh before the rotation" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraMeshRenderer::ApplyUpdateOrientation( const CUnrealNiagaraValue& rate, const CUnrealNiagaraValue& vector, const CORE::CString& moduleName,
                                                    ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( out.angularVelocity3D )
        notes.push_back( moduleName + ": several modules turn the meshes over time, the last one is used" );
    const V perAxis = V::Combine( V::Combine( vector.Resize( 3 ), rate.GetComponent( 0 ), V::OPERATION_MULTIPLY ), V::Scalar( TURN_DEGREES ), V::OPERATION_MULTIPLY );
    out.angularVelocity3D = true;
    out.angularVelocityX = perAxis.ToCurve( 0 );
    out.angularVelocityY = perAxis.ToCurve( 1 );
    out.angularVelocity = perAxis.ToCurve( 2 );
    UInt32 axes = 0;
    for ( UInt32 c=0; c<3; ++c )
        if ( std::fabs( perAxis.GetLow( 0, c ) ) > 1e-4f || std::fabs( perAxis.GetHigh( 0, c ) ) > 1e-4f )
            ++axes;
    if ( axes > 1 )
        notes.push_back( moduleName + " turns the mesh about a tilted axis: it is turned about the three mesh axes at once instead, which is the same turn only for small angles or one axis" );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraMeshRenderer::ApplyOrientationAssignment( const CUnrealNiagaraValue& quaternion, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( !IsFixed( quaternion ) || 4 != quaternion.components )
    {
        notes.push_back( "the assignment of Particles.MeshOrientation is not a constant quaternion (" + ( quaternion.note.IsNULLOrEmpty() ? CORE::CString( "it depends on the particle or on time" ) : quaternion.note ) +
                         "): the meshes keep their orientation" );
        return;
    }
    Float32 q[ 4 ];
    GetMean( quaternion, 4, q );
    const Float32 length = std::sqrt( q[ 0 ] * q[ 0 ] + q[ 1 ] * q[ 1 ] + q[ 2 ] * q[ 2 ] + q[ 3 ] * q[ 3 ] );
    if ( length < 1e-6f )
    {
        notes.push_back( "the assignment of Particles.MeshOrientation is the zero quaternion: it is left out" );
        return;
    }
    for ( UInt32 i=0; i<4; ++i )
        q[ i ] /= length;
    TurnTemplate( out, q );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraMeshRenderer::ApplyMeshIndex( const CUnrealNiagaraValue& index, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( !index.known || !index.IsConstantOverTime() )
    {
        notes.push_back( "the assignment of Particles.MeshIndex depends on the particle or on time: every particle draws the first mesh" );
        return;
    }
    Float32 low = index.GetLow( 0, 0 );
    Float32 high = index.GetHigh( 0, 0 );
    if ( low > high )
    {
        const Float32 swap = low;
        low = high;
        high = swap;
    }
    out.source.SetAttribute( "meshIndexLow", (Int32) std::floor( low ) );
    out.source.SetAttribute( "meshIndexHigh", (Int32) std::floor( high ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraMeshRenderer::ReadRenderer( CUnrealPackage& package, const CORE::CDataNode& rendererProperties, const CORE::CString& subject,
                                          CUnrealParticleMeshCache& cache, const CUnrealObjectPathResolver& resolver,
                                          ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report,
                                          ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetParticleSystem::SMeshEntry TEntry;
    const CUnrealObjectProperties props( rendererProperties );
    out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_MESH;

    // what the modules said about every mesh, and which meshes the particles draw
    TEntry orientation;
    if ( !out.meshParticles.meshes.empty() && out.meshParticles.meshes[ 0 ].mesh < 0 )
        orientation = out.meshParticles.meshes[ 0 ];
    out.meshParticles.meshes.clear();
    Int32 indexLow = 0, indexHigh = 0;
    if ( GUCEF_NULL != out.source.GetAttribute( "meshIndexLow" ) )
    {
        indexLow = out.source.GetAttributeValue( "meshIndexLow" ).AsInt32();
        indexHigh = out.source.GetAttributeValue( "meshIndexHigh" ).AsInt32();
    }
    const CORE::CString indexBinding = BoundAttribute( props, "MeshIndexBinding" );
    if ( !indexBinding.IsNULLOrEmpty() && !indexBinding.Equals( "Particles.MeshIndex", false ) )
        notes.push_back( "the mesh index of the renderer is bound to " + indexBinding + ": every particle draws the first mesh" );

    const UInt32 lodLevel = (UInt32) props.GetInt32( "LODLevel", 0 );
    const UInt32 count = props.GetCount( "Meshes" );
    GUCEF::vector< Int32 > firstSlotMaterials;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = "Meshes/" + CORE::UInt32ToString( i ) + "/";
        const CORE::CString path = props.GetString( base + "Mesh" );
        GUCEF::vector< Int32 > slotMaterials;
        const Int32 mesh = cache.GetMesh( package, path, lodLevel, subject, &slotMaterials );
        if ( mesh < 0 )
            continue;
        if ( out.meshParticles.meshes.empty() )
            firstSlotMaterials = slotMaterials;
        TEntry entry;
        entry.mesh = mesh;
        entry.weight = (Int32) i >= indexLow && (Int32) i <= indexHigh ? 1.0f : 0.0f;
        entry.scale[ 0 ] = (Float32) props.GetComponent( base + "Scale", "x", 1.0 );
        entry.scale[ 1 ] = (Float32) props.GetComponent( base + "Scale", "y", 1.0 );
        entry.scale[ 2 ] = (Float32) props.GetComponent( base + "Scale", "z", 1.0 );
        Float32 own[ 4 ];
        RotatorToQuaternion( (Float32) props.GetComponent( base + "Rotation", "pitch", 0.0 ), (Float32) props.GetComponent( base + "Rotation", "yaw", 0.0 ),
                             (Float32) props.GetComponent( base + "Rotation", "roll", 0.0 ), own );
        Multiply( orientation.rotation, own, entry.rotation );
        const Float32 pivot[ 3 ] = { (Float32) props.GetComponent( base + "PivotOffset", "x", 0.0 ), (Float32) props.GetComponent( base + "PivotOffset", "y", 0.0 ),
                                     (Float32) props.GetComponent( base + "PivotOffset", "z", 0.0 ) };
        if ( std::fabs( pivot[ 0 ] ) > 1e-6f || std::fabs( pivot[ 1 ] ) > 1e-6f || std::fabs( pivot[ 2 ] ) > 1e-6f )
        {
            const CORE::CString space = props.GetString( base + "PivotOffsetSpace" );
            if ( !space.IsNULLOrEmpty() && space.HasSubstr( "Mesh" ) < 0 )
                notes.push_back( "the pivot offset of mesh " + CORE::UInt32ToString( i ) + " is in the space " + space + ": only an offset in mesh space is carried, the offset is left out" );
            else
            {
                for ( UInt32 c=0; c<3; ++c )
                    entry.pivot[ c ] = pivot[ c ];
                notes.push_back( "the pivot offset of mesh " + CORE::UInt32ToString( i ) + " moves the mesh by the offset (the engine does not document the sign of the offset)" );
            }
        }
        out.meshParticles.meshes.push_back( entry );
    }
    if ( out.meshParticles.meshes.empty() )
        return false;
    out.renderer.mesh = out.meshParticles.meshes[ 0 ].mesh;
    // the weights of the entries that are not drawn are 0; when none is drawn the first mesh is
    Float32 total = 0.0f;
    for ( size_t e=0; e<out.meshParticles.meshes.size(); ++e )
        total += out.meshParticles.meshes[ e ].weight;
    if ( total <= 0.0f )
        out.meshParticles.meshes[ 0 ].weight = 1.0f;

    // the materials
    out.meshParticles.overrideMaterials.clear();
    if ( props.GetBool( "bOverrideMaterials", false ) )
    {
        const UInt32 overrides = props.GetCount( "OverrideMaterials" );
        for ( UInt32 m=0; m<overrides; ++m )
        {
            const CORE::CString path = props.GetString( "OverrideMaterials/" + CORE::UInt32ToString( m ) + "/ExplicitMat" );
            Int32 material = -1;
            if ( !path.IsNULLOrEmpty() && !path.Equals( "None", false ) )
                material = CUnrealMaterialImporter::AddMaterialOfPath( path, "particle_mesh_" + CORE::UInt32ToString( m ), resolver, scene, report );
            else
            if ( !BoundAttribute( props, ( "OverrideMaterials/" + CORE::UInt32ToString( m ) + "/UserParamBinding" ).C_String() ).IsNULLOrEmpty() )
                notes.push_back( "the override material " + CORE::UInt32ToString( m ) + " is bound to a user parameter: the material of the mesh is used" );
            out.meshParticles.overrideMaterials.push_back( material );
        }
    }
    out.renderer.material = -1;
    for ( size_t m=0; m<out.meshParticles.overrideMaterials.size() && out.renderer.material < 0; ++m )
        out.renderer.material = out.meshParticles.overrideMaterials[ m ];
    for ( size_t m=0; m<firstSlotMaterials.size() && out.renderer.material < 0; ++m )
        out.renderer.material = firstSlotMaterials[ m ];

    // facing and the locked axis
    const CORE::CString facing = props.GetString( "FacingMode" );
    if ( facing.HasSubstr( "CameraPosition" ) >= 0 )
        out.meshParticles.facing = ASSETCONVERTER::PARTICLEMESHFACING_CAMERAPOSITION;
    else
    if ( facing.HasSubstr( "CameraPlane" ) >= 0 )
        out.meshParticles.facing = ASSETCONVERTER::PARTICLEMESHFACING_CAMERAPLANE;
    else
    if ( facing.HasSubstr( "Velocity" ) >= 0 )
        out.meshParticles.facing = ASSETCONVERTER::PARTICLEMESHFACING_VELOCITY;
    else
        out.meshParticles.facing = ASSETCONVERTER::PARTICLEMESHFACING_DEFAULT;
    // the axes of the mesh of the source: X forward, Z up
    out.meshParticles.facingAxis[ 0 ] = 1.0f; out.meshParticles.facingAxis[ 1 ] = 0.0f; out.meshParticles.facingAxis[ 2 ] = 0.0f;
    out.meshParticles.upAxis[ 0 ] = 0.0f; out.meshParticles.upAxis[ 1 ] = 0.0f; out.meshParticles.upAxis[ 2 ] = 1.0f;
    if ( ASSETCONVERTER::PARTICLEMESHFACING_DEFAULT != out.meshParticles.facing )
        notes.push_back( "the facing mode " + facing + " turns the mesh axis +X to the direction; the engine does not document which mesh axis it takes" );
    out.meshParticles.lockedAxisEnabled = props.GetBool( "bLockedAxisEnable", false );
    if ( out.meshParticles.lockedAxisEnabled )
    {
        out.meshParticles.lockedAxis[ 0 ] = (Float32) props.GetComponent( "LockedAxis", "x", 0.0 );
        out.meshParticles.lockedAxis[ 1 ] = (Float32) props.GetComponent( "LockedAxis", "y", 0.0 );
        out.meshParticles.lockedAxis[ 2 ] = (Float32) props.GetComponent( "LockedAxis", "z", 1.0 );
        const CORE::CString space = props.GetString( "LockedAxisSpace" );
        if ( space.HasSubstr( "World" ) >= 0 )
            out.meshParticles.lockedAxisSpace = ASSETCONVERTER::PARTICLESPACE_WORLD;
        else
        if ( space.HasSubstr( "Local" ) >= 0 )
            out.meshParticles.lockedAxisSpace = ASSETCONVERTER::PARTICLESPACE_LOCAL;
        else
            out.meshParticles.lockedAxisSpace = out.simulationSpace;
    }

    // sorting
    const CORE::CString sort = props.GetString( "SortMode" );
    out.renderer.sortMode = ASSETCONVERTER::PARTICLESORT_NONE;
    if ( sort.HasSubstr( "ViewDepth" ) >= 0 || sort.HasSubstr( "ViewDistance" ) >= 0 )
        out.renderer.sortMode = ASSETCONVERTER::PARTICLESORT_DISTANCE;
    else
    if ( sort.HasSubstr( "Custom" ) >= 0 )
    {
        const CORE::CString binding = BoundAttribute( props, "CustomSortingBinding" );
        if ( binding.IsNULLOrEmpty() || binding.Equals( "Particles.NormalizedAge", false ) )
            out.renderer.sortMode = sort.HasSubstr( "Ascending" ) >= 0 ? ASSETCONVERTER::PARTICLESORT_YOUNGESTFIRST : ASSETCONVERTER::PARTICLESORT_OLDESTFIRST;
        else
            notes.push_back( "the mesh renderer sorts by " + binding + ": the particles are not sorted" );
    }

    // the sub image of the material
    out.textureSheet.enabled = false;
    const UInt32 tilesX = (UInt32) props.GetComponent( "SubImageSize", "x", 1.0 );
    const UInt32 tilesY = (UInt32) props.GetComponent( "SubImageSize", "y", 1.0 );
    if ( tilesX * tilesY > 1 )
    {
        out.textureSheet.enabled = true;
        out.textureSheet.tilesX = tilesX;
        out.textureSheet.tilesY = tilesY;
    }
    out.meshParticles.subUvBlend = props.GetBool( "bSubImageBlend", false );
    if ( out.meshParticles.subUvBlend && !out.textureSheet.enabled )
        out.meshParticles.subUvBlend = false;

    // the distance culling
    if ( props.GetBool( "bEnableCameraDistanceCulling", false ) )
    {
        out.meshParticles.minCameraDistance = (Float32) props.GetDouble( "MinCameraDistance", 0.0 );
        if ( props.Has( "MaxCameraDistance" ) )
            out.meshParticles.maxCameraDistance = (Float32) props.GetDouble( "MaxCameraDistance", 0.0 );
        else
            notes.push_back( "the distance culling of the mesh renderer keeps the maximum distance of the engine, which the pack does not state: there is no maximum" );
    }
    out.meshParticles.lodLevel = 0;
    return true;
}

void
CUnrealNiagaraMeshRenderer::ApplySpriteQuad( const ASSETCONVERTER::CAssetParticleSystem& sprites, Int32 quadMesh, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetParticleSystem::SMeshEntry TEntry;
    TEntry entry;
    if ( !out.meshParticles.meshes.empty() && out.meshParticles.meshes[ 0 ].mesh < 0 )
        entry = out.meshParticles.meshes[ 0 ];
    entry.mesh = quadMesh;
    entry.weight = 1.0f;
    out.meshParticles.meshes.clear();
    out.meshParticles.meshes.push_back( entry );
    out.meshParticles.overrideMaterials.clear();
    out.renderer.mode = ASSETCONVERTER::PARTICLERENDER_MESH;
    out.renderer.mesh = quadMesh;
    out.meshParticles.facing = ASSETCONVERTER::PARTICLEMESHFACING_DEFAULT;
    out.meshParticles.lockedAxisEnabled = false;
    out.meshParticles.facingAxis[ 0 ] = 1.0f; out.meshParticles.facingAxis[ 1 ] = 0.0f; out.meshParticles.facingAxis[ 2 ] = 0.0f;
    out.meshParticles.upAxis[ 0 ] = 0.0f; out.meshParticles.upAxis[ 1 ] = 0.0f; out.meshParticles.upAxis[ 2 ] = 1.0f;

    // the size of the sprite in centimetres is the scale of the quad of 1 cm; the factor of the system is 1
    out.startSize3D = false;
    out.startSize = ASSETCONVERTER::CAssetParticleCurve( 100.0f );
    if ( sprites.startSize3D )
    {
        out.meshParticles.scaleMin[ 0 ] = out.meshParticles.scaleMax[ 0 ] = 1.0f;
        out.meshParticles.scaleMin[ 1 ] = sprites.startSize.GetMinimum();
        out.meshParticles.scaleMax[ 1 ] = sprites.startSize.GetMaximum();
        out.meshParticles.scaleMin[ 2 ] = sprites.startSizeY.GetMinimum();
        out.meshParticles.scaleMax[ 2 ] = sprites.startSizeY.GetMaximum();
        out.meshParticles.scaleUniform = false;
    }
    else
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            out.meshParticles.scaleMin[ c ] = sprites.startSize.GetMinimum();
            out.meshParticles.scaleMax[ c ] = sprites.startSize.GetMaximum();
        }
        out.meshParticles.scaleUniform = true;
    }
    out.sizeOverLifetimeEnabled = sprites.sizeOverLifetimeEnabled;
    out.sizeOverLifetimeSeparate = false;
    if ( sprites.sizeOverLifetimeEnabled )
        out.sizeOverLifetime = sprites.sizeOverLifetime;

    // the rotation of the sprite is about the facing axis in the plane of the sprite; the rotation of the quad comes from the orientation modules only
    const bool spriteRotation = !sprites.startRotation.IsZero() || !sprites.angularVelocity.IsZero();
    if ( spriteRotation && !out.startRotation3D && !out.angularVelocity3D )
    {
        out.startRotation = ASSETCONVERTER::CAssetParticleCurve( 0.0f );
        out.angularVelocity = ASSETCONVERTER::CAssetParticleCurve( 0.0f );
        notes.push_back( "the sprite rotation (Particles.SpriteRotation) of sprites aligned to Particles.MeshOrientation is not carried: the quad turns by the orientation only" );
    }
    notes.push_back( "the sprites are aligned to Particles.MeshOrientation (AlignSpriteToMeshOrientation) and drawn as a quad that faces the +X axis of the orientation with +Z up; the engine does not document which axes of the orientation the module takes" );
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
