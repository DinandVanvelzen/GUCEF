/*
 *  assetpluginUNREAL_TestApp: Tests of the DNA reader and converter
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

#include <string.h>
#include <math.h>

#include "gucef_test_framework.h"
#include "assetpluginUNREAL_CUnrealDnaConverter.h"
#include "AssetConverterLib_CRigLogicConverter.h"
#include "gucefANIMATION_CRigLogicInstance.h"
#include "TestUnrealDna.h"

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Writes the big endian layers of a DNA */
class CDnaWriter
{
    public:

    GUCEF::vector< UInt8 > bytes;

    void U16( UInt32 v ) { bytes.push_back( (UInt8) ( v >> 8 ) ); bytes.push_back( (UInt8) v ); }
    void U32( UInt32 v ) { U16( v >> 16 ); U16( v & 0xFFFF ); }
    void F32( Float32 v ) { UInt32 bits; memcpy( &bits, &v, 4 ); U32( bits ); }
    void Text( const char* text ) { const UInt32 n = (UInt32) strlen( text ); U32( n ); bytes.insert( bytes.end(), text, text + n ); }
    void U16s( const UInt16* values, UInt32 n ) { U32( n ); for ( UInt32 i=0; i<n; ++i ) U16( values[ i ] ); }
    void U32s( const UInt32* values, UInt32 n ) { U32( n ); for ( UInt32 i=0; i<n; ++i ) U32( values[ i ] ); }
    void F32s( const Float32* values, UInt32 n ) { U32( n ); for ( UInt32 i=0; i<n; ++i ) F32( values[ i ] ); }
    void Texts( const char* const* values, UInt32 n ) { U32( n ); for ( UInt32 i=0; i<n; ++i ) Text( values[ i ] ); }
    void Mapping( const UInt16* lods, UInt32 lodCount, const UInt16* const* lists, const UInt32* sizes, UInt32 n )
    {
        U16s( lods, lodCount );
        U32( n );
        for ( UInt32 i=0; i<n; ++i )
            U16s( lists[ i ], sizes[ i ] );
    }
};

/** The descriptor layer */
void
WriteDescriptor( CDnaWriter& w, UInt32 translationUnit, UInt32 axisZ )
{
    w.Text( "Test" ); w.U16( 1 ); w.U16( 2 ); w.U16( 3 );
    w.U32( 1 ); w.Text( "k" ); w.Text( "v" );
    w.U16( translationUnit ); w.U16( 0 ); w.U16( 0 ); w.U16( 2 ); w.U16( axisZ );
    w.U16( 2 ); w.U16( 1 ); w.Text( "A1" ); w.Text( "MH.6" );
}

/** Three joints root, spine_04 under it and FACIAL_C_Jaw under that, two LODs, two meshes, two blend shape channels */
void
WriteDefinition( CDnaWriter& w, Float32 rootY, Float32 spineY, bool swapMeshLods )
{
    const UInt16 jointLods[ 2 ] = { 0, 1 };
    const UInt16 j0[ 3 ] = { 0, 1, 2 }, j1[ 2 ] = { 0, 1 };
    const UInt16* jl[ 2 ] = { j0, j1 };
    const UInt32 js[ 2 ] = { 3, 2 };
    w.Mapping( jointLods, 2, jl, js, 2 );
    const UInt16 bsLods[ 2 ] = { 0, 1 };
    const UInt16 b0[ 2 ] = { 0, 1 };
    const UInt16* bl[ 2 ] = { b0, b0 };
    const UInt32 bs[ 2 ] = { 2, 0 };
    w.Mapping( bsLods, 2, bl, bs, 2 );
    const UInt16 amLods[ 2 ] = { 0, 1 };
    const UInt16 a0[ 1 ] = { 0 };
    const UInt16* al[ 2 ] = { a0, a0 };
    const UInt32 as[ 2 ] = { 1, 1 };
    w.Mapping( amLods, 2, al, as, 2 );
    // per level of detail the index of the list the level uses, as the real files have it (the identity, or a level that shares a list)
    const UInt16 meshLods[ 2 ] = { (UInt16) ( swapMeshLods ? 1 : 0 ), (UInt16) ( swapMeshLods ? 0 : 1 ) };
    const UInt16 m0[ 1 ] = { 0 }, m1[ 1 ] = { 1 };
    const UInt16* ml[ 2 ] = { m0, m1 };
    w.Mapping( meshLods, 2, ml, as, 2 );
    const char* const gui[ 1 ] = { "gui_a" };
    const char* const raw[ 2 ] = { "raw_a", "raw_b" };
    const char* const joints[ 3 ] = { "root", "spine_04", "FACIAL_C_Jaw" };
    const char* const shapes[ 2 ] = { "bs_open", "bs_wide" };
    const char* const maps[ 1 ] = { "map_a" };
    const char* const meshes[ 2 ] = { "head_lod0_mesh", "head_lod1_mesh" };
    w.Texts( gui, 1 ); w.Texts( raw, 2 ); w.Texts( joints, 3 ); w.Texts( shapes, 2 ); w.Texts( maps, 1 ); w.Texts( meshes, 2 );
    const UInt16 meshOfChannel[ 2 ] = { 0, 0 }, channelOfMesh[ 2 ] = { 0, 1 };
    w.U16s( meshOfChannel, 2 ); w.U16s( channelOfMesh, 2 );
    const UInt16 hierarchy[ 3 ] = { 0, 0, 1 };
    w.U16s( hierarchy, 3 );
    const Float32 xs[ 3 ] = { 0, 0, 0 }, ys[ 3 ] = { rootY, spineY, 50 }, zs[ 3 ] = { 0, 0, 10 }, rot[ 3 ] = { 0, 0, 0 };
    w.F32s( xs, 3 ); w.F32s( ys, 3 ); w.F32s( zs, 3 );
    w.F32s( rot, 3 ); w.F32s( rot, 3 ); w.F32s( rot, 3 );
}

/** One GUI control into one raw control, a PSD, one joint group that moves the jaw, two blend shape outputs, one animated map */
void
WriteBehavior( CDnaWriter& w )
{
    w.U16( 1 );
    const UInt16 inputs[ 1 ] = { 0 }, outputs[ 1 ] = { 0 };
    const Float32 from[ 1 ] = { 0 }, to[ 1 ] = { 1 }, slope[ 1 ] = { 1 }, cut[ 1 ] = { 0 };
    w.U16s( inputs, 1 ); w.U16s( outputs, 1 ); w.F32s( from, 1 ); w.F32s( to, 1 ); w.F32s( slope, 1 ); w.F32s( cut, 1 );
    // the row of a PSD is an input of the behaviour: the PSD values follow the 2 raw controls
    const UInt16 psdRows[ 1 ] = { 2 }, psdCols[ 1 ] = { 1 };
    const Float32 psdValues[ 1 ] = { 1.0f };
    w.U16s( psdRows, 1 ); w.U16s( psdCols, 1 ); w.F32s( psdValues, 1 );
    w.U16( 27 ); w.U16( 2 );
    w.U32( 1 );
    const UInt16 lods[ 2 ] = { 2, 0 }, groupInputs[ 2 ] = { 0, 1 }, groupOutputs[ 2 ] = { 18, 19 }, groupJoints[ 1 ] = { 2 };
    const Float32 values[ 4 ] = { 0.1f, 0.0f, 0.0f, 0.2f };
    w.U16s( lods, 2 ); w.U16s( groupInputs, 2 ); w.U16s( groupOutputs, 2 ); w.F32s( values, 4 ); w.U16s( groupJoints, 1 );
    const UInt16 bsLods[ 2 ] = { 2, 0 }, bsInputs[ 2 ] = { 0, 1 }, bsOutputs[ 2 ] = { 0, 1 };
    w.U16s( bsLods, 2 ); w.U16s( bsInputs, 2 ); w.U16s( bsOutputs, 2 );
    const UInt16 amLods[ 2 ] = { 1, 1 };
    w.U16s( amLods, 2 );
    // the animated map reads a pose input of the solvers: the inputs are the 2 raw controls, 1 PSD and then the 2 poses
    const UInt16 poseInputs[ 1 ] = { 4 };
    w.U16s( poseInputs, 1 ); w.U16s( outputs, 1 ); w.F32s( from, 1 ); w.F32s( to, 1 ); w.F32s( slope, 1 ); w.F32s( cut, 1 );
}

/** One mesh: positions, texture coordinates, normals, layouts, faces, skin, targets */
void
WriteMesh( CDnaWriter& w, UInt32 vertices, bool withTargets )
{
    w.U32( 0 );
    const Float32 px[ 4 ] = { 0, 1, 1, 0 }, py[ 4 ] = { 0, 0, 1, 1 }, pz[ 4 ] = { 0, 0, 0, 0 };
    w.F32s( px, vertices ); w.F32s( py, vertices ); w.F32s( pz, vertices );
    const Float32 u[ 4 ] = { 0, 1, 1, 0 }, v[ 4 ] = { 0, 0, 0.25f, 1 };
    w.F32s( u, vertices ); w.F32s( v, vertices );
    const Float32 nx[ 1 ] = { 0 }, ny[ 1 ] = { 0 }, nz[ 1 ] = { 1 };
    w.F32s( nx, 1 ); w.F32s( ny, 1 ); w.F32s( nz, 1 );
    const UInt32 layout[ 4 ] = { 0, 1, 2, 3 }, normalLayout[ 4 ] = { 0, 0, 0, 0 };
    w.U32s( layout, vertices ); w.U32s( layout, vertices ); w.U32s( normalLayout, vertices );
    w.U32( 1 );
    w.U32s( layout, vertices );
    w.U16( 2 );
    w.U32( vertices );
    for ( UInt32 p=0; p<vertices; ++p )
    {
        if ( p < 2 )
        {
            const Float32 wt[ 1 ] = { 1.0f };
            const UInt16 jt[ 1 ] = { 2 };
            w.F32s( wt, 1 ); w.U16s( jt, 1 );
        }
        else
        {
            const Float32 wt[ 2 ] = { 0.5f, 0.5f };
            const UInt16 jt[ 2 ] = { 1, 2 };
            w.F32s( wt, 2 ); w.U16s( jt, 2 );
        }
    }
    if ( !withTargets )
    {
        w.U32( 0 );
        return;
    }
    w.U32( 2 );
    for ( UInt32 t=0; t<2; ++t )
    {
        const Float32 dx[ 2 ] = { 0.0f, 0.0f }, dy[ 2 ] = { 0.25f, 0.25f }, dz[ 2 ] = { 0.0f, 0.5f };
        const UInt32 targetVertices[ 2 ] = { 2, 3 };
        w.F32s( dx, 2 ); w.F32s( dy, 2 ); w.F32s( dz, 2 ); w.U32s( targetVertices, 2 ); w.U16( t );
    }
}

/** A mesh of 10 vertices around (0, y, 10) that the jaw (joint 2) alone moves: no targets */
void
WriteCloudMesh( CDnaWriter& w, Float32 y )
{
    const UInt32 n = 10;
    w.U32( 0 );
    Float32 px[ 10 ], py[ 10 ], pz[ 10 ], u[ 10 ], v[ 10 ];
    UInt32 layout[ 10 ], normalLayout[ 10 ];
    for ( UInt32 i=0; i<n; ++i )
    {
        px[ i ] = ( (Float32) ( i % 5 ) - 2.0f ) * 0.2f;
        py[ i ] = y + ( i < 5 ? -0.5f : 0.5f );
        pz[ i ] = 10.0f;
        u[ i ] = (Float32) i / 10.0f;
        v[ i ] = 0.5f;
        layout[ i ] = i;
        normalLayout[ i ] = 0;
    }
    w.F32s( px, n ); w.F32s( py, n ); w.F32s( pz, n );
    w.F32s( u, n ); w.F32s( v, n );
    const Float32 nx[ 1 ] = { 0 }, ny[ 1 ] = { 0 }, nz[ 1 ] = { 1 };
    w.F32s( nx, 1 ); w.F32s( ny, 1 ); w.F32s( nz, 1 );
    w.U32s( layout, n ); w.U32s( layout, n ); w.U32s( normalLayout, n );
    w.U32( 1 );
    w.U32s( layout, n );
    w.U16( 1 );
    w.U32( n );
    for ( UInt32 p=0; p<n; ++p )
    {
        const Float32 wt[ 1 ] = { 1.0f };
        const UInt16 jt[ 1 ] = { 2 };
        w.F32s( wt, 1 ); w.U16s( jt, 1 );
    }
    w.U32( 0 );
}

/** The flavours of the whole file that BuildDna() makes besides the plain one */
enum EDnaFlavor
{
    DNAFLAVOR_PLAIN = 0,
    DNAFLAVOR_ML_CONTROL = 1,           /**< mlbh names one machine learned control: the pose controls move up one input */
    DNAFLAVOR_ML_NETWORK = 2,           /**< mlbh holds a neural network (leaky ReLU 0.25 of 2 raw_a + raw_b + 0.5 into input 3) in the mesh region "lips" of mesh 0 */
    DNAFLAVOR_QUATERNION_JOINT = 4,     /**< jbmd gives joint 2 another rotation representation */
    DNAFLAVOR_NO_RBFE = 8,              /**< rbfe is left out */
    DNAFLAVOR_TWIST_SWING = 16,         /**< twsw holds entries */
    DNAFLAVOR_BAD_SOLVER_SIZE = 32,     /**< the byte size that rbfb states for its solver is wrong */
    DNAFLAVOR_DESCRIPTOR_EXT = 64,      /**< the layer dsce: sequence yzx, signs +1, -1, +1, face winding */
    DNAFLAVOR_BAD_DESCRIPTOR_EXT = 128, /**< dsce names a sequence beyond the six */
    DNAFLAVOR_ML_EXT = 256,             /**< mlbe holds one type (gather, MLP, scatter of the network; none at LOD 1) and one ML joint attribute */
    DNAFLAVOR_BAD_NETWORK_SIZE = 512,   /**< the byte size that mlbh states for its network is wrong */
    DNAFLAVOR_CLOUD_LOCAL = 1024,       /**< the first mesh holds 10 vertices that only the jaw moves, around the jaw as the local reading of the translations puts it */
    DNAFLAVOR_CLOUD_WORLD = 2048        /**< the same around the jaw as the world reading puts it */
};

/** The whole file; 'cutGeometry' drops the last bytes of the geometry layer, 'version' is the one of the header */
void
BuildDna( GUCEF::vector< UInt8 >& out, UInt32 version, UInt32 translationUnit, UInt32 axisZ, Float32 rootY, Float32 spineY, UInt32 cutGeometry, bool swapMeshLods = false, UInt32 flavor = DNAFLAVOR_PLAIN )
{
    CDnaWriter desc, defn, bhvr, geom, mlbh, rbfb, rbfe, jbmd, twsw, dsce, mlbe;
    WriteDescriptor( desc, translationUnit, axisZ );
    WriteDefinition( defn, rootY, spineY, swapMeshLods );
    WriteBehavior( bhvr );
    geom.U32( 2 );
    if ( flavor & DNAFLAVOR_CLOUD_LOCAL )
        WriteCloudMesh( geom, rootY + spineY + 50.0f );
    else if ( flavor & DNAFLAVOR_CLOUD_WORLD )
        WriteCloudMesh( geom, 50.0f );
    else
        WriteMesh( geom, 4, true );
    WriteMesh( geom, 3, false );

    // machine learned behaviour: the names of the controls, the LOD mapping of the networks, the mesh regions (names per mesh, networks
    // per mesh and region) and the networks (a byte size, output and input indices, layers: biases, weights, activation id and parameters)
    const UInt32 ml = ( flavor & DNAFLAVOR_ML_CONTROL ) ? 1 : 0;
    const char* const mlNames[ 1 ] = { "ml_a" };
    mlbh.Texts( mlNames, ml );
    if ( flavor & DNAFLAVOR_ML_NETWORK )
    {
        const UInt16 lods[ 2 ] = { 0, 0 }, list[ 1 ] = { 0 };
        const UInt16* lists[ 1 ] = { list };
        const UInt32 sizes[ 1 ] = { 1 };
        mlbh.Mapping( lods, 2, lists, sizes, 1 );
        const char* const regions[ 1 ] = { "lips" };
        mlbh.U32( 2 ); mlbh.Texts( regions, 1 ); mlbh.Texts( regions, 0 );
        mlbh.U32( 2 ); mlbh.U32( 1 ); mlbh.U16s( list, 1 ); mlbh.U32( 0 );
        mlbh.U32( 1 );
        CDnaWriter network;
        const UInt16 outputs[ 1 ] = { 3 }, inputs[ 2 ] = { 0, 1 };
        const Float32 biases[ 1 ] = { 0.5f }, weights[ 2 ] = { 2.0f, 1.0f }, parameters[ 1 ] = { 0.25f };
        network.U16s( outputs, 1 ); network.U16s( inputs, 2 );
        network.U32( 1 ); network.F32s( biases, 1 ); network.F32s( weights, 2 ); network.U16( 2 ); network.F32s( parameters, 1 );
        mlbh.U32( (UInt32) network.bytes.size() + ( ( flavor & DNAFLAVOR_BAD_NETWORK_SIZE ) ? 2 : 0 ) );
        mlbh.bytes.insert( mlbh.bytes.end(), network.bytes.begin(), network.bytes.end() );
    }
    else
        for ( UInt32 i=0; i<5; ++i )
            mlbh.U32( 0 );
    // the extension: per type the LOD mappings of the sets, the operations of each set (parameters, dependency sets and operations,
    // type), then the joints (parameter keys and values, input and output indices); empty, as the real files have it, without the flavour
    if ( flavor & DNAFLAVOR_ML_EXT )
    {
        mlbe.U32( 1 );
        mlbe.U32( 3 );
        const UInt16 lods[ 2 ] = { 0, 1 }, list[ 1 ] = { 0 };
        const UInt16* lists[ 2 ] = { list, list };
        const UInt32 sizes[ 2 ] = { 1, 0 };
        for ( UInt32 s=0; s<3; ++s )
            mlbe.Mapping( lods, 2, lists, sizes, 2 );
        const UInt32 gather[ 2 ] = { 0, 1 }, mlp[ 1 ] = { 0 }, scatter[ 1 ] = { 3 };
        const UInt16 set0[ 1 ] = { 0 }, set1[ 1 ] = { 1 }, op0[ 1 ] = { 0 };
        mlbe.U32( 3 );
        mlbe.U32( 1 ); mlbe.U32s( gather, 2 ); mlbe.U16s( set0, 0 ); mlbe.U16s( op0, 0 ); mlbe.U16( 1 );
        mlbe.U32( 1 ); mlbe.U32s( mlp, 1 ); mlbe.U16s( set0, 1 ); mlbe.U16s( op0, 1 ); mlbe.U16( 3 );
        mlbe.U32( 1 ); mlbe.U32s( scatter, 1 ); mlbe.U16s( set1, 1 ); mlbe.U16s( op0, 1 ); mlbe.U16( 2 );
        const UInt16 keys[ 1 ] = { 1 }, values[ 1 ] = { 1 }, jointInputs[ 1 ] = { 3 }, jointOutputs[ 1 ] = { 1 };     // the y translation of joint 0
        mlbe.U16s( keys, 1 ); mlbe.U16s( values, 1 ); mlbe.U16s( jointInputs, 1 ); mlbe.U16s( jointOutputs, 1 );
    }
    else
        for ( UInt32 i=0; i<5; ++i )
            mlbe.U32( 0 );

    // one interpolative solver of two poses on the two raw controls, radius 45 degrees
    {
        const UInt16 lods[ 2 ] = { 0, 0 };
        const UInt16 list[ 1 ] = { 0 };
        rbfb.U16s( lods, 2 );
        rbfb.U32( 1 ); rbfb.U16s( list, 1 );
        rbfb.U32( 1 );
        CDnaWriter solver;
        solver.Text( "solver_a" );
        const UInt16 raw[ 2 ] = { 0, 1 }, poses[ 2 ] = { 0, 1 };
        const Float32 targets[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.0f };
        solver.U16s( raw, 2 ); solver.U16s( poses, 2 ); solver.F32s( targets, 4 );
        solver.F32( 45.0f ); solver.F32( 0.001f );
        solver.U16( 1 ); solver.U16( 1 ); solver.U16( 0 ); solver.U16( 0 ); solver.U16( 0 ); solver.U16( 2 );
        rbfb.U32( (UInt32) solver.bytes.size() + ( ( flavor & DNAFLAVOR_BAD_SOLVER_SIZE ) ? 2 : 0 ) );
        rbfb.bytes.insert( rbfb.bytes.end(), solver.bytes.begin(), solver.bytes.end() );
        rbfb.U32( 2 ); rbfb.Text( "p_default" ); rbfb.F32( 1.0f ); rbfb.Text( "p_turn" ); rbfb.F32( 0.5f );
    }

    // the controls of the poses (the first list) and per pose what it reads and writes: input (raw controls + PSDs + machine learned controls + k)
    const char* const poseControls[ 2 ] = { "headTurnUpU", "headTurnDownU" };
    rbfe.Texts( poseControls, 2 );
    rbfe.U32( 2 );
    {
        const UInt16 none[ 1 ] = { 0 }, in[ 1 ] = { 0 };
        const UInt16 out0[ 1 ] = { (UInt16) ( 3 + ml ) }, out1[ 1 ] = { (UInt16) ( 4 + ml ) };
        const Float32 w0[ 1 ] = { 1.0f }, w1[ 1 ] = { 0.5f };
        rbfe.U16s( none, 0 ); rbfe.U16s( out0, 1 ); rbfe.F32s( w0, 1 );
        rbfe.U16s( in, 1 ); rbfe.U16s( out1, 1 ); rbfe.F32s( w1, 1 );
    }

    // the representation of the outputs of the three joints
    jbmd.U32( 3 );
    for ( UInt32 j=0; j<3; ++j )
    {
        jbmd.U16( 0 ); jbmd.U16( ( flavor & DNAFLAVOR_QUATERNION_JOINT ) && 2 == j ? 1 : 0 ); jbmd.U16( 0 );
    }
    if ( flavor & DNAFLAVOR_TWIST_SWING )
    {
        // one twist about y and one swing about z of the quaternion held by the inputs 0 to 3, writing joint 2
        const Float32 weight[ 1 ] = { 0.5f };
        const UInt16 outputJoint[ 1 ] = { 2 }, inputs[ 4 ] = { 0, 1, 2, 3 };
        twsw.U32( 1 ); twsw.F32s( weight, 1 ); twsw.U16s( outputJoint, 1 ); twsw.U16s( inputs, 4 ); twsw.U16( 1 );
        twsw.U32( 1 ); twsw.F32s( weight, 1 ); twsw.U16s( outputJoint, 1 ); twsw.U16s( inputs, 4 ); twsw.U16( 2 );
    }
    else
    {
        twsw.U32( 0 ); twsw.U32( 0 );
    }
    if ( flavor & ( DNAFLAVOR_DESCRIPTOR_EXT | DNAFLAVOR_BAD_DESCRIPTOR_EXT ) )
    {
        dsce.U32( ( flavor & DNAFLAVOR_BAD_DESCRIPTOR_EXT ) ? 6 : 3 ); dsce.U32( 1 ); dsce.U32( 0xFFFFFFFFu ); dsce.U32( 1 ); dsce.bytes.push_back( 0 );
    }

    geom.bytes.resize( geom.bytes.size() - cutGeometry );
    const CDnaWriter* sections[ 11 ] = { &desc, &defn, &bhvr, &geom, &mlbh, &rbfb, &rbfe, &jbmd, &twsw, &dsce, &mlbe };
    const char* ids[ 11 ] = { "desc", "defn", "bhvr", "geom", "mlbh", "rbfb", "rbfe", "jbmd", "twsw", "dsce", "mlbe" };
    GUCEF::vector< const CDnaWriter* > written;
    GUCEF::vector< const char* > writtenIds;
    for ( UInt32 s=0; s<11; ++s )
        if ( !( ( flavor & DNAFLAVOR_NO_RBFE ) && 6 == s ) && !( 9 == s && !( flavor & ( DNAFLAVOR_DESCRIPTOR_EXT | DNAFLAVOR_BAD_DESCRIPTOR_EXT ) ) ) )
        {
            written.push_back( sections[ s ] );
            writtenIds.push_back( ids[ s ] );
        }
    const UInt32 count = (UInt32) written.size();
    CDnaWriter w;
    w.bytes.push_back( 'D' ); w.bytes.push_back( 'N' ); w.bytes.push_back( 'A' );
    w.U16( 2 ); w.U16( version ); w.U32( count );
    UInt32 offset = 3 + 8 + count * 16;
    for ( UInt32 s=0; s<count; ++s )
    {
        w.bytes.insert( w.bytes.end(), writtenIds[ s ], writtenIds[ s ] + 4 );
        w.U16( 1 ); w.U16( s < 4 ? 1 : 0 ); w.U32( offset ); w.U32( (UInt32) written[ s ]->bytes.size() );
        offset += (UInt32) written[ s ]->bytes.size();
    }
    for ( UInt32 s=0; s<count; ++s )
        w.bytes.insert( w.bytes.end(), written[ s ]->bytes.begin(), written[ s ]->bytes.end() );
    out = w.bytes;
}

bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/** A character with the joints root and spine_04 in the scene axes: root at height rootZ, spine_04 at height spineLocalZ above it */
void
MakeBodyScene( CAssetScene& scene, CUnrealCharacterAssembler::SResult& assembly, Float32 rootZ, Float32 spineLocalZ )
{
    assembly.rootNode = scene.AddNode( "Test" );
    const UInt32 root = scene.AddNode( "root", (Int32) assembly.rootNode );
    const UInt32 spine = scene.AddNode( "spine_04", (Int32) root );
    scene.nodes[ root ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, rootZ );
    scene.nodes[ spine ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, spineLocalZ );
    CAssetSkin skin;
    skin.name = "Test";
    skin.joints.push_back( root );
    skin.joints.push_back( spine );
    skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( root ).InverseAffine() );
    skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( spine ).InverseAffine() );
    skin.skeletonRoot = (Int32) root;
    scene.skins.push_back( skin );
    assembly.skinIndex = 0;
    assembly.jointNodes.push_back( root );
    assembly.jointNodes.push_back( spine );
    assembly.bodyHolderNode = scene.AddNode( "body", (Int32) assembly.rootNode );
}

/** The body of MakeBodyScene with joint frames turned about X: root has the rotation 'rootDegrees', spine_04 the extra local rotation 'spineDegrees'; the offsets are laid out so that the world positions are root (0, 0, 10) and spine_04 (0, 0, 110) when spineDegrees is 0 */
void
MakeTurnedBodyScene( CAssetScene& scene, CUnrealCharacterAssembler::SResult& assembly, Float32 rootDegrees, Float32 spineDegrees )
{
    MakeBodyScene( scene, assembly, 10.0f, 0.0f );
    const UInt32 root = assembly.jointNodes[ 0 ], spine = assembly.jointNodes[ 1 ];
    const Float32 rootHalf = rootDegrees * 0.5f * 3.14159265358979f / 180.0f, spineHalf = spineDegrees * 0.5f * 3.14159265358979f / 180.0f;
    scene.nodes[ root ].transform.rotation.x = sinf( rootHalf );
    scene.nodes[ root ].transform.rotation.w = cosf( rootHalf );
    scene.nodes[ spine ].transform.rotation.x = sinf( spineHalf );
    scene.nodes[ spine ].transform.rotation.w = cosf( spineHalf );
    // 100 along the scene Z of the root frame turned by 90 degrees about X: along its local Y
    scene.nodes[ spine ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 100.0f, 0.0f );
    scene.skins[ 0 ].inverseBindMatrices[ 0 ] = scene.GetWorldMatrix( root ).InverseAffine();
    scene.skins[ 0 ].inverseBindMatrices[ 1 ] = scene.GetWorldMatrix( spine ).InverseAffine();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealDnaTests( void )
{
        GUCEF_TESTFW_TESTCASE( "DNA reader: the layers of a DNA 2.5 give their values and the layers that are not decoded stay as bytes" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 0, 100, 0 );
            ASSERT_TRUE( CUnrealDnaReader::IsDna( &bytes[ 0 ], bytes.size() ) );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( 2 == dna.GetGeneration() && 5 == dna.GetVersion() && 10 == dna.GetSections().size() );
            const CUnrealDnaReader::SDescriptor& d = dna.GetDescriptor();
            ASSERT_TRUE( "Test" == d.name && 1 == d.archetype && 2 == d.gender && 3 == d.age && 1 == d.metadata.size() && "k" == d.metadata[ 0 ].first && "v" == d.metadata[ 0 ].second );
            ASSERT_TRUE( 0 == d.translationUnit && 0 == d.coordinateSystem[ 0 ] && 2 == d.coordinateSystem[ 1 ] && 4 == d.coordinateSystem[ 2 ] && 2 == d.lodCount && 1 == d.maxLod && "A1" == d.complexity && "MH.6" == d.databaseName );
            ASSERT_TRUE( dna.HasDefinition() && dna.HasBehavior() && dna.HasGeometry() );
            const CUnrealDnaReader::SDefinition& f = dna.GetDefinition();
            ASSERT_TRUE( 3 == f.joints.size() && "FACIAL_C_Jaw" == f.joints[ 2 ] && 2 == f.meshes.size() && 2 == f.blendShapes.size() && 1 == f.guiControls.size() && 2 == f.rawControls.size() && 1 == f.animatedMaps.size() );
            ASSERT_TRUE( 2 == f.jointLods.lods.size() && 1 == f.jointLods.lods[ 1 ] && 2 == f.jointLods.indices.size() && 3 == f.jointLods.indices[ 0 ].size() && 2 == f.jointLods.indices[ 1 ].size() && 1 == f.meshLods.indices[ 1 ][ 0 ] );
            ASSERT_TRUE( 1 == f.jointHierarchy[ 2 ] && Near( f.neutralTranslations[ 1 ][ 2 ], 50.0, 1e-6 ) && Near( f.neutralTranslations[ 2 ][ 2 ], 10.0, 1e-6 ) );
            const CUnrealDnaReader::SBehavior& b = dna.GetBehavior();
            ASSERT_TRUE( 1 == b.psdCount && 27 == b.jointRows && 2 == b.jointColumns && 1 == b.jointGroups.size() && 4 == b.jointGroups[ 0 ].values.size() && 2 == b.jointGroups[ 0 ].joints[ 0 ] );
            ASSERT_TRUE( 1 == b.guiToRaw.inputs.size() && Near( b.guiToRaw.to[ 0 ], 1.0, 1e-6 ) && 2 == b.blendShapeOutputs.size() && 1 == b.rawToAnimatedMaps.outputs.size() );
            ASSERT_TRUE( 2 == dna.GetMeshes().size() );
            const CUnrealDnaReader::SMesh& mesh = dna.GetMeshes()[ 0 ];
            ASSERT_TRUE( 4 == mesh.GetPositionCount() && 1 == mesh.GetFaceCount() && 4 == mesh.faceCorners.size() && 2 == mesh.maxInfluences && 6 == mesh.skinWeights.size() && 2 == mesh.targets.size() );
            ASSERT_TRUE( 3 == dna.GetMeshes()[ 1 ].GetPositionCount() && 0 == dna.GetMeshes()[ 1 ].targets.size() );
            ASSERT_TRUE( 1 == dna.GetSections()[ 0 ].versionA && 1 == dna.GetSections()[ 0 ].versionB && 0 == dna.GetSections()[ 4 ].versionB && 2 == dna.GetSolverPoseNames().size() && "headTurnDownU" == dna.GetSolverPoseNames()[ 1 ] );
            ASSERT_TRUE( dna.GetUndecodedSectionIds().IsNULLOrEmpty() && dna.FindSection( "twsw" )->decoded && !dna.HasDescriptorExt() && -1 == dna.GetFaceWindingOrder() && dna.GetTwists().empty() && dna.GetSwings().empty() && dna.FindSection( "rbfb" )->decoded && dna.FindSection( "geom" )->decoded );

            // the RBF layers: one interpolative solver of two poses on the two raw controls, the poses with what they read and write
            ASSERT_TRUE( dna.HasRbf() && 1 == dna.GetRbf().solvers.size() && 2 == dna.GetRbf().poses.size() && 0 == dna.GetMlControlNames().size() && dna.GetMachineLearning().networks.empty() && dna.GetMachineLearning().types.empty() );
            const CAssetRigLogic::SRbfSolver& solver = dna.GetRbf().solvers[ 0 ];
            ASSERT_TRUE( "solver_a" == solver.name && 2 == solver.rawControls.size() && 1 == solver.rawControls[ 1 ] && 2 == solver.poses.size() && 1 == solver.poses[ 1 ] && 4 == solver.targetValues.size() && Near( solver.targetValues[ 2 ], 1.0, 1e-6 ) );
            ASSERT_TRUE( Near( solver.radius, 45.0, 1e-6 ) && Near( solver.weightThreshold, 0.001, 1e-6 ) && 1 == solver.solverType && !solver.automaticRadius && 0 == solver.distanceMethod && 0 == solver.functionType && 2 == solver.twistAxis );
            const CAssetRigLogic::SRbfPose& pose = dna.GetRbf().poses[ 1 ];
            ASSERT_TRUE( "p_turn" == pose.name && Near( pose.scale, 0.5, 1e-6 ) && 1 == pose.inputControls.size() && 0 == pose.inputControls[ 0 ] && 1 == pose.outputControls.size() && 4 == pose.outputControls[ 0 ] && Near( pose.outputWeights[ 0 ], 0.5, 1e-6 ) );
            ASSERT_TRUE( 2 == dna.GetRbf().solverLods.lods.size() && 1 == dna.GetRbf().solverLods.indices.size() && dna.HasJointRepresentations() && 3 == dna.GetJointRepresentations().rotation.size() && 0 == dna.GetJointRepresentations().rotation[ 2 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA reader: another version, a bad signature and a damaged layer are refused by name" )
        try
        {
            CUnrealDnaReader dna;
            CORE::CString error;
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 3, 0, 4, 0, 100, 0 );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "generation 2 version 3" ) >= 0 );
            BuildDna( bytes, 8, 0, 4, 0, 100, 0 );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) && 8 == dna.GetVersion() );
            bytes[ 0 ] = 'X';
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "signature" ) >= 0 );
            BuildDna( bytes, 5, 0, 4, 0, 100, 6 );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "'geom'" ) >= 0 );
            ASSERT_FALSE( dna.HasGeometry() && dna.HasDefinition() );
            // a section that lies beyond the data
            BuildDna( bytes, 5, 0, 4, 0, 100, 0 );
            bytes.resize( bytes.size() - 8 );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "beyond" ) >= 0 );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], 2, error ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA reader: the RBF, machine learning and joint representation layers: variants, and damaged layers refused by name" )
        try
        {
            CUnrealDnaReader dna;
            CORE::CString error;
            GUCEF::vector< UInt8 > bytes;

            // a machine learned control: its name is read and the pose controls follow it (the DNA numbers them that way)
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( 1 == dna.GetMlControlNames().size() && "ml_a" == dna.GetMlControlNames()[ 0 ] && dna.GetMachineLearning().networks.empty() && dna.GetUndecodedSectionIds().IsNULLOrEmpty() );
            ASSERT_TRUE( 4 == dna.GetRbf().poses[ 0 ].outputControls[ 0 ] && 5 == dna.GetRbf().poses[ 1 ].outputControls[ 0 ] );

            // a neural network with its mesh region and LOD mapping, and the extension with its operation sets and joints, are decoded
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL | DNAFLAVOR_ML_NETWORK | DNAFLAVOR_ML_EXT );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( dna.GetUndecodedSectionIds().IsNULLOrEmpty() && 1 == dna.GetMlControlNames().size() && dna.FindSection( "mlbh" )->decoded && dna.FindSection( "mlbe" )->decoded );
            {
                const CUnrealDnaReader::SMachineLearning& ml = dna.GetMachineLearning();
                ASSERT_TRUE( 2 == ml.networkLods.lods.size() && 1 == ml.networkLods.indices.size() && 2 == ml.regionNames.size() && 1 == ml.regionNames[ 0 ].size() && "lips" == ml.regionNames[ 0 ][ 0 ] );
                ASSERT_TRUE( 2 == ml.regionNetworks.size() && 1 == ml.regionNetworks[ 0 ].size() && 0 == ml.regionNetworks[ 0 ][ 0 ][ 0 ] && ml.regionNetworks[ 1 ].empty() );
                ASSERT_TRUE( 1 == ml.networks.size() && 1 == ml.networks[ 0 ].outputIndices.size() && 3 == ml.networks[ 0 ].outputIndices[ 0 ] && 2 == ml.networks[ 0 ].inputIndices.size() );
                ASSERT_TRUE( 1 == ml.networks[ 0 ].layers.size() && 2 == ml.networks[ 0 ].layers[ 0 ].activation && 0.25f == ml.networks[ 0 ].layers[ 0 ].activationParameters[ 0 ] && 2.0f == ml.networks[ 0 ].layers[ 0 ].weights[ 0 ] && 0.5f == ml.networks[ 0 ].layers[ 0 ].biases[ 0 ] );
                ASSERT_TRUE( 1 == ml.types.size() && 3 == ml.types[ 0 ].setLods.size() && 3 == ml.types[ 0 ].sets.size() && 3 == ml.types[ 0 ].sets[ 1 ][ 0 ].type && 0 == ml.types[ 0 ].sets[ 1 ][ 0 ].dependencySets[ 0 ] );
                ASSERT_TRUE( 2 == ml.types[ 0 ].sets[ 0 ][ 0 ].parameters.size() && 3 == ml.types[ 0 ].sets[ 2 ][ 0 ].parameters[ 0 ] && 1 == ml.types[ 0 ].sets[ 2 ][ 0 ].dependencySets[ 0 ] );
                ASSERT_TRUE( 1 == ml.jointInputs.size() && 3 == ml.jointInputs[ 0 ] && 1 == ml.jointOutputs[ 0 ] && 1 == ml.jointParameterKeys[ 0 ] && 1 == ml.jointParameterValues[ 0 ] );
            }
            // a network of another size than it states, a cut extension
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL | DNAFLAVOR_ML_NETWORK | DNAFLAVOR_BAD_NETWORK_SIZE );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "'mlbh'" ) >= 0 && error.HasSubstr( "neural network 0" ) >= 0 );
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL | DNAFLAVOR_ML_NETWORK | DNAFLAVOR_ML_EXT );
            {
                CUnrealDnaReader probe;
                ASSERT_TRUE( probe.Read( &bytes[ 0 ], bytes.size(), error ) );
                bytes[ probe.FindSection( "mlbe" )->offset + 7 ] = 0x40;       // the count of the LOD mappings of the type
            }
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "'mlbe'" ) >= 0 );

            // twist and swing setups and the descriptor extension are decoded
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_TWIST_SWING | DNAFLAVOR_DESCRIPTOR_EXT );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( dna.GetUndecodedSectionIds().IsNULLOrEmpty() && dna.HasTwistSwing() && 1 == dna.GetTwists().size() && 1 == dna.GetSwings().size() );
            ASSERT_TRUE( 1 == dna.GetTwists()[ 0 ].twistAxis && 2 == dna.GetSwings()[ 0 ].twistAxis && 1 == dna.GetTwists()[ 0 ].outputJoints.size() && 2 == dna.GetTwists()[ 0 ].outputJoints[ 0 ] &&
                         4 == dna.GetSwings()[ 0 ].inputControls.size() && 3 == dna.GetSwings()[ 0 ].inputControls[ 3 ] && Near( dna.GetTwists()[ 0 ].blendWeights[ 0 ], 0.5, 1e-6 ) );
            ASSERT_TRUE( dna.HasDescriptorExt() && 3 == dna.GetRotationSequence() && Near( dna.GetRotationSigns()[ 0 ], 1.0, 1e-6 ) && Near( dna.GetRotationSigns()[ 1 ], -1.0, 1e-6 ) && Near( dna.GetRotationSigns()[ 2 ], 1.0, 1e-6 ) && 0 == dna.GetFaceWindingOrder() );
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_BAD_DESCRIPTOR_EXT );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "dsce" ) >= 0 );
            // a twsw that is cut inside its second list
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_TWIST_SWING );
            {
                CUnrealDnaReader probe;
                ASSERT_TRUE( probe.Read( &bytes[ 0 ], bytes.size(), error ) );
                bytes[ probe.FindSection( "twsw" )->offset + 7 ] = 0x40;       // the count of the blend weights of the first twist
            }
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "twsw" ) >= 0 );

            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_QUATERNION_JOINT );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( 1 == dna.GetJointRepresentations().rotation[ 2 ] && 0 == dna.GetJointRepresentations().rotation[ 1 ] );

            // rbfb without rbfe, a solver of another size than it states, a layer that is cut
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_NO_RBFE );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "rbfb" ) >= 0 && error.HasSubstr( "rbfe" ) >= 0 );
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_BAD_SOLVER_SIZE );
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "'rbfb'" ) >= 0 );
            BuildDna( bytes, 5, 0, 4, 0, 100, 0 );
            UInt32 rbfeOffset = 0;
            {
                CUnrealDnaReader probe;
                ASSERT_TRUE( probe.Read( &bytes[ 0 ], bytes.size(), error ) );
                ASSERT_TRUE( GUCEF_NULL != probe.FindSection( "rbfe" ) );
                rbfeOffset = probe.FindSection( "rbfe" )->offset;
            }
            bytes[ rbfeOffset + 3 ] = 0x7F;                // the count of names of the rbfe layer
            ASSERT_FALSE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( error.HasSubstr( "'rbfe'" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: the RBF solvers, their poses and the machine learned controls reach the rig logic; what is not evaluated is named" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL | DNAFLAVOR_ML_NETWORK | DNAFLAVOR_QUATERNION_JOINT | DNAFLAVOR_TWIST_SWING );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            CAssetScene scene;
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            const CAssetRigLogic& rig = scene.rigLogics[ 0 ];
            ASSERT_TRUE( 1 == rig.mlControls.size() && 2 == rig.rbfPoseControls.size() && 3 == rig.solverInputCount && 5 == rig.rbfPoses[ 1 ].outputControls[ 0 ] );
            CORE::CString problem;
            ASSERT_TRUE( rig.IsValid( problem ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "mlbh" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "jbmd" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "twsw" ) );
            ASSERT_FALSE( rig.extras.GetAttributeValueOrChildValueByName( "jointRepresentationNonDefault" ).AsBool( false ) );
            ASSERT_TRUE( GUCEF_NULL == rig.solvers.FindChild( "mlbh" ) && GUCEF_NULL == rig.solvers.FindChild( "twsw" ) && GUCEF_NULL == rig.solvers.FindChild( "rbfb" ) );
            // the quaternion joint, the twist and swing setups and the descriptor extension reach the rig; the rotation of the quaternion joint stays in the axes of the DNA
            ASSERT_TRUE( 3 == rig.jointRotationRepresentations.size() && 1 == rig.jointRotationRepresentations[ 2 ] && 0 == rig.jointRotationRepresentations[ 1 ] );
            ASSERT_TRUE( 1 == rig.twists.size() && 1 == rig.swings.size() && 2 == rig.swings[ 0 ].twistAxis && 2 == rig.twists[ 0 ].outputJoints[ 0 ] && 4 == rig.twists[ 0 ].inputControls.size() );
            ASSERT_TRUE( 9 == rig.quaternionSpace.size() && Near( rig.quaternionSpaceDeterminant, -1.0, 1e-6 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: the neural network of mlbh (legacy form) and the operation sets of mlbe drive the ML control, the ML joints of mlbe a joint output in the runtime" )
        try
        {
            // the network: leaky ReLU (0.25) of 2 raw_a + raw_b + 0.5 into input 3 (ml_a: 2 raw controls, 1 PSD, then the ML control);
            // raw_a = -1, raw_b = 0.5: -2 + 0.5 + 0.5 = -1, times 0.25 = -0.25; raw_a = 1, raw_b = 0.5: 2 + 0.5 + 0.5 = 3
            for ( int pass=0; pass<2; ++pass )
            {
                GUCEF::vector< UInt8 > bytes;
                BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL | DNAFLAVOR_ML_NETWORK | ( 1 == pass ? DNAFLAVOR_ML_EXT : 0 ) );
                CUnrealDnaReader dna;
                CORE::CString error;
                ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
                CAssetScene scene;
                CConversionReport report;
                CUnrealDnaConverter::SFaceResult face;
                ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
                const CAssetRigLogic& rig = scene.rigLogics[ 0 ];
                ASSERT_TRUE( 1 == rig.ml.regionNames.size() && "head_lod0_mesh/lips" == rig.ml.regionNames[ 0 ] && 1 == rig.ml.networks.size() && 0 == rig.ml.networks[ 0 ].maskIndex );
                ASSERT_TRUE( 1 == rig.ml.types.size() && 3 == rig.ml.types[ 0 ].sets.size() && 2 == rig.ml.types[ 0 ].sets[ 1 ].lodOperations.size() );
                if ( 0 == pass )
                {
                    // the legacy form: gather, MLP and scatter per network, the LOD mapping of the networks for every set, no joints
                    ASSERT_TRUE( 2 == rig.ml.types[ 0 ].sets[ 0 ].operations[ 0 ].parameters.size() && ANIMATION::CRigLogicDefinition::MLOPERATION_MLP == rig.ml.types[ 0 ].sets[ 1 ].operations[ 0 ].type );
                    ASSERT_TRUE( 3 == rig.ml.types[ 0 ].sets[ 2 ].operations[ 0 ].parameters[ 0 ] && 1 == rig.ml.types[ 0 ].sets[ 2 ].lodOperations[ 1 ].size() && rig.ml.jointInputs.empty() );
                }
                else
                    ASSERT_TRUE( rig.ml.types[ 0 ].sets[ 1 ].lodOperations[ 1 ].empty() && 1 == rig.ml.jointInputs.size() );

                ANIMATION::CRigLogicDefinition definition;
                CConversionReport toRuntime;
                ASSERT_TRUE( CRigLogicConverter::ToDefinition( rig, &scene, definition, toRuntime, "test" ) );
                ASSERT_TRUE( 1 == definition.GetContent().mlControlNames.size() );
                ANIMATION::CRigLogicInstance instance;
                ASSERT_TRUE( instance.Bind( definition ) );
                instance.SetRawControl( 0, -1.0f );
                instance.SetRawControl( 1, 0.5f );
                instance.Evaluate( 0 );
                ASSERT_TRUE( Near( instance.GetInputs()[ 3 ], -0.25, 1e-6 ) );
                instance.SetRawControl( 0, 1.0f );
                instance.Evaluate( 0 );
                ASSERT_TRUE( Near( instance.GetInputs()[ 3 ], 3.0, 1e-6 ) );
                if ( 1 == pass )
                {
                    // the ML joint of mlbe adds the ML control (3) to the y translation of joint 0, which the conversion of the axes (x z y) moves to z;
                    // the rig without the ML joint gives the rest of the joint outputs
                    ASSERT_TRUE( 3 == definition.GetContent().ml.coordinateSystem.size() && 2 == definition.GetContent().ml.coordinateSystem[ 1 ] && !definition.GetContent().ml.rotationsInRadians );
                    ASSERT_TRUE( 2 == definition.GetContent().ml.lodJoints.size() && 9 == definition.GetContent().ml.outputSpace.size() && 1.0f == definition.GetContent().ml.outputSpace[ 5 ] );
                    ASSERT_TRUE( 0 == CountReportItems( toRuntime, REPORTITEM_WARNING, "machine learned joints" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "mlbe" ) );
                    CAssetScene plainScene = scene;
                    plainScene.rigLogics[ 0 ].ml.jointInputs.clear();
                    plainScene.rigLogics[ 0 ].ml.jointOutputs.clear();
                    ANIMATION::CRigLogicDefinition plainDefinition;
                    ASSERT_TRUE( CRigLogicConverter::ToDefinition( plainScene.rigLogics[ 0 ], &plainScene, plainDefinition, toRuntime, "test" ) );
                    ANIMATION::CRigLogicInstance plain;
                    ASSERT_TRUE( plain.Bind( plainDefinition ) );
                    plain.SetRawControl( 0, 1.0f );
                    plain.SetRawControl( 1, 0.5f );
                    plain.Evaluate( 0 );
                    for ( UInt32 o=0; o<9; ++o )
                        ASSERT_TRUE( Near( instance.GetJointDeltas()[ o ] - plain.GetJointDeltas()[ o ], 2 == o ? 3.0 : 0.0, 1e-5 ) );
                }
                // the region mask 0 writes the default value 0
                ASSERT_TRUE( instance.SetMlRegionMask( 0, 0.0f ) );
                instance.Evaluate( 0 );
                ASSERT_TRUE( 0.0f == instance.GetInputs()[ 3 ] );
                // LOD 1: the legacy mapping runs the network, the mlbe mapping runs nothing and the value stays
                instance.SetMlRegionMask( 0, 1.0f );
                instance.Evaluate( 1 );
                ASSERT_TRUE( Near( instance.GetInputs()[ 3 ], 0 == pass ? 3.0 : 0.0, 1e-6 ) );
            }

            // an ML joint rotation of Euler angles into a joint with Euler angles is left out by name: the rotation type value (the last 2 bytes
            // of the keys, values, inputs and outputs lists at the end of mlbe: values[ 0 ] 14 bytes from the end) to Euler angles, the output to rx of joint 0
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, false, DNAFLAVOR_ML_CONTROL | DNAFLAVOR_ML_NETWORK | DNAFLAVOR_ML_EXT );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            const UInt32 end = dna.FindSection( "mlbe" )->offset + dna.FindSection( "mlbe" )->size;
            bytes[ end - 14 ] = 0; bytes[ end - 13 ] = 0;
            bytes[ end - 2 ] = 0; bytes[ end - 1 ] = 3;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( 0 == dna.GetMachineLearning().jointParameterValues[ 0 ] && 3 == dna.GetMachineLearning().jointOutputs[ 0 ] );
            CAssetScene scene;
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            ASSERT_TRUE( scene.rigLogics[ 0 ].ml.jointInputs.empty() && 1 == CountReportItems( report, REPORTITEM_WARNING, "Euler angles into joints with Euler angles" ) );
            ANIMATION::CRigLogicDefinition definition;
            CConversionReport toRuntime;
            ASSERT_TRUE( CRigLogicConverter::ToDefinition( scene.rigLogics[ 0 ], &scene, definition, toRuntime, "test" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: a face on a skeleton of its own: levels, vertices, skin, morph targets in the axes of the engine, rig logic" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 0, 100, 0 );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            CAssetScene scene;
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            ASSERT_TRUE( 3 == face.addedJoints && 0 == face.mergedJoints && 2 == face.levelCount && 1 == scene.skins.size() && 3 == scene.skins[ 0 ].joints.size() );
            ASSERT_TRUE( 2 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() && 1 == scene.lodGroups.size() );
            const CAssetSubMesh& head = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( 4 == head.GetVertexCount() && 2 == head.GetTriangleCount() && 2 == head.influencesPerVertex && "Test_head" == scene.materials[ (size_t) head.materialIndex ].name && face.headMaterial == head.materialIndex );
            // (x, y, z) of the DNA is (x, z, y): the corner (1, 1, 0) is (1, 0, 1), the V runs down
            ASSERT_TRUE( Near( head.positions[ 6 ], 1.0, 1e-6 ) && Near( head.positions[ 7 ], 0.0, 1e-6 ) && Near( head.positions[ 8 ], 1.0, 1e-6 ) );
            ASSERT_TRUE( Near( head.normals[ 1 ], 1.0, 1e-6 ) && Near( head.normals[ 2 ], 0.0, 1e-6 ) && Near( head.uvSets[ 0 ][ 5 ], 0.75, 1e-6 ) );
            // the axis swap mirrors the mesh: the corners of the quad 0 1 2 3 come out as 0 2 1 and 0 3 2, and the front side faces the way the normal of the DNA points (+Y here)
            ASSERT_TRUE( 6 == head.indices.size() && 0 == head.indices[ 0 ] && 2 == head.indices[ 1 ] && 1 == head.indices[ 2 ] && 0 == head.indices[ 3 ] && 3 == head.indices[ 4 ] && 2 == head.indices[ 5 ] );
            {
                const Float32* a = &head.positions[ 0 ]; const Float32* b = &head.positions[ head.indices[ 1 ] * 3 ]; const Float32* c = &head.positions[ head.indices[ 2 ] * 3 ];
                const Float32 faceNormalY = ( b[ 2 ] - a[ 2 ] ) * ( c[ 0 ] - a[ 0 ] ) - ( b[ 0 ] - a[ 0 ] ) * ( c[ 2 ] - a[ 2 ] );
                ASSERT_TRUE( faceNormalY > 0.0f );
            }
            ASSERT_TRUE( 2 == head.morphTargets.size() && "bs_open" == head.morphTargets[ 0 ].name && "bs_wide" == head.morphTargets[ 1 ].name && 12 == head.morphTargets[ 0 ].positionDeltas.size() );
            ASSERT_TRUE( Near( head.morphTargets[ 0 ].positionDeltas[ 2 * 3 + 2 ], 0.25, 1e-6 ) && Near( head.morphTargets[ 0 ].positionDeltas[ 3 * 3 + 1 ], 0.5, 1e-6 ) && Near( head.morphTargets[ 0 ].positionDeltas[ 0 ], 0.0, 1e-6 ) );
            ASSERT_TRUE( 12 == head.morphTargets[ 0 ].normalDeltas.size() && 2 == face.morphTargets );
            // the skin: joint indices are those of the skin, the jaw is the third
            ASSERT_TRUE( 2 == head.joints[ 0 ] && Near( head.weights[ 0 ], 1.0, 1e-6 ) && 1 == head.joints[ 4 ] && 2 == head.joints[ 5 ] && Near( head.weights[ 5 ], 0.5, 1e-6 ) );
            ASSERT_TRUE( 3 == scene.meshes[ 1 ].subMeshes[ 0 ].GetVertexCount() && "Test_head" == scene.materials[ (size_t) scene.meshes[ 1 ].subMeshes[ 0 ].materialIndex ].name && 1 == scene.materials.size() );
            // the rig logic
            ASSERT_TRUE( 1 == scene.rigLogics.size() && 0 == face.rigLogic );
            const CAssetRigLogic& rig = scene.rigLogics[ 0 ];
            ASSERT_TRUE( 1 == rig.guiControls.size() && 2 == rig.rawControls.size() && 2 == rig.blendShapes.size() && 3 == rig.jointOfOutput.size() && 2 == rig.jointOfOutput[ 2 ] && !rig.neutralRotationsAreQuaternions && 9 == rig.quaternionSpace.size() );
            ASSERT_TRUE( 1 == rig.jointGroups.size() && rig.rotationOrder == "XYZ" && 0 == rig.solvers.GetNrOfDirectChildNodes() && 1 == rig.rbfSolvers.size() && 2 == rig.rbfPoses.size() && 2 == rig.rbfPoseControls.size() && rig.mlControls.empty() );
            // the radius of the solver is in radians: 45 degrees; the solvers of both levels are the one solver
            ASSERT_TRUE( Near( rig.rbfSolvers[ 0 ].radius, 0.78539816, 1e-6 ) && 2 == rig.rbfLodSolvers.size() && 1 == rig.rbfLodSolvers[ 1 ].size() && 0 == rig.rbfLodSolvers[ 1 ][ 0 ] );
            // the rows of the jaw that the DNA leaves out are added as zeros: output 18 (x) stays, 19 (y) takes the z row (zeros), 20 (z) takes the y row
            const CAssetRigLogic::SJointGroup& group = rig.jointGroups[ 0 ];
            ASSERT_TRUE( 2 == rig.solverInputCount && 3 == group.outputs.size() && 18 == group.outputs[ 0 ] && 19 == group.outputs[ 1 ] && 20 == group.outputs[ 2 ] && 3 == group.lods[ 0 ] && 0 == group.lods[ 1 ] && 6 == group.values.size() );
            ASSERT_TRUE( Near( group.values[ 0 ], 0.1, 1e-6 ) && Near( group.values[ 3 ], 0.0, 1e-6 ) && Near( group.values[ 4 ], 0.0, 1e-6 ) && Near( group.values[ 5 ], 0.2, 1e-6 ) );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "rows of zeros were added" ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "not consistent" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "split over groups" ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "not decoded" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "jbmd" ) );
            ASSERT_TRUE( Near( scene.nodes[ scene.skins[ 0 ].joints[ 2 ] ].transform.position.y, 10.0, 1e-5 ) && Near( scene.nodes[ scene.skins[ 0 ].joints[ 2 ] ].transform.position.z, 50.0, 1e-5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: a DNA that shares no joint with a skin reads its neutral translations from the vertices that only one joint moves" )
        try
        {
            for ( UInt32 world=0; world<2; ++world )
            {
                GUCEF::vector< UInt8 > bytes;
                BuildDna( bytes, 5, 0, 4, 10, 100, 0, false, 0 == world ? DNAFLAVOR_CLOUD_LOCAL : DNAFLAVOR_CLOUD_WORLD );
                CUnrealDnaReader dna;
                CORE::CString error;
                ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
                CAssetScene scene;
                CConversionReport report;
                CUnrealDnaConverter::SFaceResult face;
                ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
                ASSERT_TRUE( ( 1 == world ) == face.worldTranslations );
                ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, 0 == world ? "read as local to the parent: the 1 joints that alone move at least 8 vertices" : "read as world space: the 1 joints that alone move at least 8 vertices" ) );
                ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "nothing here confirms" ) );
                // the jaw lies where the vertices are: (0, 10, 160) local, (0, 10, 50) world, in the axes of the engine
                const MATH::TFloat32Matrix4D jaw = scene.GetWorldMatrix( scene.skins[ 0 ].joints[ 2 ] );
                ASSERT_TRUE( Near( jaw( 2, 3 ), 0 == world ? 160.0 : 50.0, 1e-3 ) );
            }

            // the plain test DNA has too few vertices that one joint alone moves: the reading stays an approximation, named
            GUCEF::vector< UInt8 > plain;
            BuildDna( plain, 5, 0, 4, 10, 100, 0 );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &plain[ 0 ], plain.size(), error ) );
            CAssetScene scene;
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "no joint alone moves enough vertices to measure" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: joints merge into the skin of the body by name; the skin says whether the translations are local or world" )
        try
        {
            for ( UInt32 world=0; world<2; ++world )
            {
                // the DNA has root at height 10 and spine_04 at 100 (cm, y up)
                GUCEF::vector< UInt8 > bytes;
                BuildDna( bytes, 5, 0, 4, 10, 100, 0 );
                CUnrealDnaReader dna;
                CORE::CString error;
                ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
                CAssetScene scene;
                CUnrealCharacterAssembler::SResult assembly;
                // world space reading: spine_04 is 90 above the root; local reading: it is 100 above the root
                MakeBodyScene( scene, assembly, 10.0f, 0 == world ? 100.0f : 90.0f );
                CConversionReport report;
                CUnrealDnaConverter::SFaceResult face;
                ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", &assembly, scene, report, face ) );
                ASSERT_TRUE( 2 == face.mergedJoints && 1 == face.addedJoints && 3 == scene.skins[ 0 ].joints.size() && 0 == face.skinJointOfDnaJoint[ 0 ] && 1 == face.skinJointOfDnaJoint[ 1 ] && 2 == face.skinJointOfDnaJoint[ 2 ] );
                ASSERT_TRUE( ( 1 == world ) == face.worldTranslations );
                ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, 0 == world ? "local to the parent" : "world space" ) );
                // the jaw is 50 up and 10 front of spine_04 in the DNA: (0, 10, 50) in the axes of the engine; a world reading puts it at (0, 10, 50) from the origin
                const MATH::TFloat32Matrix4D jaw = scene.GetWorldMatrix( scene.skins[ 0 ].joints[ 2 ] );
                const MATH::TFloat32Matrix4D spine = scene.GetWorldMatrix( scene.skins[ 0 ].joints[ 1 ] );
                if ( 1 == world )
                    ASSERT_TRUE( Near( jaw( 1, 3 ), 10.0, 1e-4 ) && Near( jaw( 2, 3 ), 50.0, 1e-4 ) );
                else
                    ASSERT_TRUE( Near( jaw( 1, 3 ) - spine( 1, 3 ), 10.0, 1e-4 ) && Near( jaw( 2, 3 ) - spine( 2, 3 ), 50.0, 1e-4 ) );
                ASSERT_TRUE( 1 == scene.rigLogics.size() && 3 == scene.rigLogics[ 0 ].jointOfOutput.size() && 1 == scene.rigLogics[ 0 ].skin + 1 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: the rig of a body DNA goes on the skin of the body without meshes, next to the rig of the face" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 10, 100, 0 );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            CAssetScene scene;
            CUnrealCharacterAssembler::SResult assembly;
            MakeBodyScene( scene, assembly, 10.0f, 100.0f );
            const size_t meshesBefore = scene.meshes.size();
            const size_t nodesBefore = scene.nodes.size();
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult body;
            ASSERT_TRUE( CUnrealDnaConverter::AddBodyRig( dna, "Test", assembly, scene, report, body ) );
            // the joints the skin has are merged, the rig logic is named for the body and holds the behaviour, no mesh or LOD group is added
            ASSERT_TRUE( 2 == body.mergedJoints && 1 == body.addedJoints && meshesBefore == scene.meshes.size() && 0 == body.levelCount && 0 == body.morphTargets );
            ASSERT_TRUE( 1 == scene.rigLogics.size() && "Test_body" == scene.rigLogics[ 0 ].name && 0 == body.rigLogic && scene.rigLogics[ 0 ].skin == (Int32) assembly.skinIndex );
            ASSERT_TRUE( 3 == scene.rigLogics[ 0 ].jointOfOutput.size() && 1 == scene.rigLogics[ 0 ].jointGroups.size() && 1 == scene.rigLogics[ 0 ].rbfSolvers.size() );
            ASSERT_TRUE( scene.lodGroups.empty() && nodesBefore + 1 == scene.nodes.size() );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Rig of the body from the DNA" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "texture coordinates" ) );

            // a face and a body rig make two rig logics on the one skin
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", &assembly, scene, report, face ) );
            ASSERT_TRUE( 2 == scene.rigLogics.size() && "Test_face" == scene.rigLogics[ 1 ].name );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: skin frames that are the frames of the DNA turned by 90 degrees about X: the added joints keep their place, the rig is converted to the frames of the skin" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 10, 100, 0 );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            CAssetScene scene;
            CUnrealCharacterAssembler::SResult assembly;
            MakeTurnedBodyScene( scene, assembly, 90.0f, 0.0f );
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", &assembly, scene, report, face ) );
            ASSERT_TRUE( face.frameConverted && !face.worldTranslations && 1 == face.addedJoints );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "turned by one rotation" ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "joint frames of the skin differ" ) );
            // the jaw is where the DNA has it: 10 in front of and 50 above spine_04, which is at 110
            const MATH::TFloat32Matrix4D jaw = scene.GetWorldMatrix( scene.skins[ 0 ].joints[ 2 ] );
            ASSERT_TRUE( Near( jaw( 0, 3 ), 0.0, 1e-3 ) && Near( jaw( 1, 3 ), 10.0, 1e-3 ) && Near( jaw( 2, 3 ), 160.0, 1e-3 ) );
            // its frame is the frame of the DNA (the identity in the axes of the engine) turned like the frames of the skin
            ASSERT_TRUE( Near( jaw( 0, 0 ), 1.0, 1e-4 ) && Near( jaw( 1, 2 ), -1.0, 1e-4 ) && Near( jaw( 2, 1 ), 1.0, 1e-4 ) && Near( jaw( 1, 1 ), 0.0, 1e-4 ) );
            // the rows of the joint matrix of the jaw: x of the DNA drives the jaw along x, y of the DNA (z of the engine) turned into y of the frame of the skin
            const CAssetRigLogic& rig = scene.rigLogics[ 0 ];
            // the PSD matrix of the DNA names its row as input 2 (after the 2 raw controls): the rig names the PSD, 0
            ASSERT_TRUE( 1 == rig.psdRows.size() && 0 == rig.psdRows[ 0 ] && 1 == rig.psdColumns[ 0 ] );
            ASSERT_TRUE( 1 == rig.jointGroups.size() );
            const CAssetRigLogic::SJointGroup& group = rig.jointGroups[ 0 ];
            ASSERT_TRUE( 2 == group.inputs.size() && group.values.size() == group.outputs.size() * 2 );
            Float32 expected[ 3 ][ 2 ] = { { 0.1f, 0.0f }, { 0.0f, 0.2f }, { 0.0f, 0.0f } };
            for ( UInt32 row=0; row<3; ++row )
            {
                size_t found = group.outputs.size();
                for ( size_t r=0; r<group.outputs.size(); ++r )
                    if ( group.outputs[ r ] == 18 + row )
                        found = r;
                ASSERT_TRUE( found < group.outputs.size() );
                ASSERT_TRUE( Near( group.values[ found * 2 ], expected[ row ][ 0 ], 1e-6 ) && Near( group.values[ found * 2 + 1 ], expected[ row ][ 1 ], 1e-6 ) );
            }
            // the neutral pose of the rig is in the frames of the skin: (0, 10, 50) of the engine turned by -90 degrees about X is (0, 50, -10)
            ASSERT_TRUE( Near( rig.neutralTranslations[ 6 ], 0.0, 1e-4 ) && Near( rig.neutralTranslations[ 7 ], 50.0, 1e-4 ) && Near( rig.neutralTranslations[ 8 ], -10.0, 1e-4 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: joints of the skin that do not agree on one turn of the frames leave the poses as they are, named in the report" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 10, 100, 0 );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            CAssetScene scene;
            CUnrealCharacterAssembler::SResult assembly;
            MakeTurnedBodyScene( scene, assembly, 90.0f, 45.0f );
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", &assembly, scene, report, face ) );
            ASSERT_TRUE( !face.frameConverted );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "not by one rotation that maps axes onto axes" ) );
            ASSERT_TRUE( Near( scene.rigLogics[ 0 ].neutralTranslations[ 7 ], 10.0, 1e-4 ) && Near( scene.rigLogics[ 0 ].neutralTranslations[ 8 ], 50.0, 1e-4 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: units and a coordinate system that are not converted are refused by name; the head tile of the body is hidden" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            CUnrealDnaReader dna;
            CORE::CString error;
            CAssetScene scene;
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            BuildDna( bytes, 5, 1, 4, 0, 100, 0 );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_FALSE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_ERROR, "only centimetres and degrees" ) );
            BuildDna( bytes, 5, 0, 5, 0, 100, 0 );
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_FALSE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_ERROR, "only left, up, front" ) );

            // the body has a submesh on the head tile and one on the body tile
            CUnrealCharacterAssembler::SResult assembly;
            MakeBodyScene( scene, assembly, 0.0f, 100.0f );
            CAssetMaterial headTile, bodyTile;
            headTile.name = "Body_UDIM1001";
            bodyTile.name = "Body";
            scene.materials.push_back( headTile );
            scene.materials.push_back( bodyTile );
            CAssetMesh mesh;
            mesh.name = "body";
            CAssetSubMesh a, b;
            for ( UInt32 i=0; i<3; ++i )
            {
                a.indices.push_back( i );
                b.indices.push_back( i );
            }
            a.positions.assign( 9, 0.0f );
            b.positions.assign( 9, 0.0f );
            a.materialIndex = 0;
            b.materialIndex = 1;
            mesh.subMeshes.push_back( a );
            mesh.subMeshes.push_back( b );
            scene.meshes.push_back( mesh );
            const UInt32 node = scene.AddNode( "body_mesh", (Int32) assembly.bodyHolderNode );
            scene.nodes[ node ].mesh = (Int32) scene.meshes.size() - 1;
            ASSERT_TRUE( 1 == CUnrealDnaConverter::HideBodyHead( assembly, "Test face from DNA", scene, report ) );
            ASSERT_TRUE( 1 == scene.hiddenFaceSets.size() && scene.hiddenFaceSets[ 0 ].active && 0 != scene.meshes[ 0 ].subMeshes[ 0 ].hiddenBy && 0 == scene.meshes[ 0 ].subMeshes[ 1 ].hiddenBy );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: a level of detail uses the list of meshes its entry in the mapping names" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildDna( bytes, 5, 0, 4, 0, 100, 0, true );
            CUnrealDnaReader dna;
            CORE::CString error;
            ASSERT_TRUE( dna.Read( &bytes[ 0 ], bytes.size(), error ) );
            ASSERT_TRUE( 1 == dna.GetDefinition().meshLods.lods[ 0 ] && 0 == dna.GetDefinition().meshLods.lods[ 1 ] );
            CAssetScene scene;
            CConversionReport report;
            CUnrealDnaConverter::SFaceResult face;
            ASSERT_TRUE( CUnrealDnaConverter::AddFace( dna, "Test", GUCEF_NULL, scene, report, face ) );
            // level 0 uses the second list (the mesh with 3 vertices), level 1 the first (4 vertices)
            ASSERT_TRUE( 2 == scene.meshes.size() && 3 == scene.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() && 4 == scene.meshes[ 1 ].subMeshes[ 0 ].GetVertexCount() );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "not consistent" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DNA converter: area weighted normals of a triangle list, the kind of a mesh from its name" )
        try
        {
            const Float32 positions[ 12 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0 };
            const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
            CUnrealDnaConverter::TFloatVector normals;
            CUnrealDnaConverter::ComputeNormals( CUnrealDnaConverter::TFloatVector( positions, positions + 12 ), CUnrealDnaConverter::TUInt32Vector( indices, indices + 6 ), normals );
            ASSERT_TRUE( 12 == normals.size() );
            for ( UInt32 v=0; v<4; ++v )
                ASSERT_TRUE( Near( normals[ v * 3 ], 0.0, 1e-6 ) && Near( normals[ v * 3 + 1 ], 0.0, 1e-6 ) && Near( normals[ v * 3 + 2 ], 1.0, 1e-6 ) );
            ASSERT_TRUE( "head" == CUnrealDnaConverter::GetMeshKind( "head_lod0_mesh" ) && "eyeLeft" == CUnrealDnaConverter::GetMeshKind( "eyeLeft_lod7_mesh" ) && "teeth" == CUnrealDnaConverter::GetMeshKind( "teeth" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
