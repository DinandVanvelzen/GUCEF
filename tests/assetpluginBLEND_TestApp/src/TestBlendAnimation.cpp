/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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


#include <math.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBlendHelpers.h"
#include "TestBlendAnimation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

static const Float32 Pi = 3.14159265f;

/** BezTriple.ipo of the interpolation modes */
static const Int32 InterpolationConstant = 0;
static const Int32 InterpolationLinear = 1;
static const Int32 InterpolationBezier = 2;

/** The bit of Bone.flag that says that the bone does not deform */
static const Int32 BoneNoDeform = 1 << 6;

/** A key of a curve: the frame, the value, how the segment after it is interpolated and the slopes (per frame) of its handles */
class CTestKey
{
    public:

    CTestKey( Float32 frame, Float32 value, Int32 interpolation, Float32 slopeIn, Float32 slopeOut )
        : frame( frame ), value( value ), interpolation( interpolation ), slopeIn( slopeIn ), slopeOut( slopeOut )
    {
    }

    Float32 frame;
    Float32 value;
    Int32 interpolation;
    Float32 slopeIn;
    Float32 slopeOut;
};

/** A curve of an action: the RNA path with the array index, the keys, the Cycles modifier and where the handles sit in the interval */
class CTestCurve
{
    public:

    CTestCurve( const CORE::CString& path, Int32 index )
        : path( path ), index( index ), keys(), cycleBefore( 0 ), cycleAfter( 0 ), handleFraction( 1.0f / 3.0f )
    {
    }

    CTestCurve& Key( Float32 frame, Float32 value, Int32 interpolation = InterpolationLinear, Float32 slopeIn = 0.0f, Float32 slopeOut = 0.0f )
    {
        keys.push_back( CTestKey( frame, value, interpolation, slopeIn, slopeOut ) );
        return *this;
    }

    CTestCurve& Cycles( Int32 before, Int32 after )
    {
        cycleBefore = before;
        cycleAfter = after;
        return *this;
    }

    CTestCurve& Handles( Float32 fraction )
    {
        handleFraction = fraction;
        return *this;
    }

    CORE::CString path;
    Int32 index;
    GUCEF::vector< CTestKey > keys;
    Int32 cycleBefore;
    Int32 cycleAfter;
    Float32 handleFraction;
};

typedef GUCEF::vector< CTestCurve > TCurveVector;

/** A slot of a layered action: its handle, its identifier ("OBCube") and its curves */
class CTestSlot
{
    public:

    CTestSlot( Int32 handle, const CORE::CString& identifier )
        : handle( handle ), identifier( identifier ), curves()
    {
    }

    CTestSlot& Curve( const CTestCurve& curve )
    {
        curves.push_back( curve );
        return *this;
    }

    Int32 handle;
    CORE::CString identifier;
    TCurveVector curves;
};

/** A strip of the NLA */
class CTestStrip
{
    public:

    CTestStrip( const CORE::CString& name, UInt64 action, Float32 start, Float32 end, Float32 actionStart, Float32 actionEnd, Float32 repeat = 1.0f, Int32 type = 0, Int32 blendMode = 0 )
        : name( name ), action( action ), start( start ), end( end ), actionStart( actionStart ), actionEnd( actionEnd ), repeat( repeat ), type( type ), blendMode( blendMode )
    {
    }

    CORE::CString name;
    UInt64 action;
    Float32 start;
    Float32 end;
    Float32 actionStart;
    Float32 actionEnd;
    Float32 repeat;
    Int32 type;
    Int32 blendMode;
};

/** A bone: the matrix of its rest pose in the space of the armature (column-major, the head is the translation) */
class CTestBone
{
    public:

    CTestBone( const CORE::CString& name, Int32 parent, Float32 headX, Float32 headY, Float32 headZ, Float32 length = 1.0f, Int32 flag = 0 )
        : name( name ), parent( parent ), length( length ), flag( flag )
    {
        const Float32 identity[ 16 ] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, headX,headY,headZ,1 };
        memcpy( matrix, identity, sizeof( matrix ) );
        head[ 0 ] = headX; head[ 1 ] = headY; head[ 2 ] = headZ;
    }

    /** The bone with the rotation of the matrix (the 3 by 3 part, column-major) */
    CTestBone& Rotate( const Float32* columns9 )
    {
        for ( UInt32 c=0; c<3; ++c )
            for ( UInt32 r=0; r<3; ++r )
                matrix[ c * 4 + r ] = columns9[ c * 3 + r ];
        return *this;
    }

    CORE::CString name;
    Int32 parent;
    Float32 matrix[ 16 ];
    Float32 head[ 3 ];
    Float32 length;
    Int32 flag;
};

typedef GUCEF::vector< CTestBone > TBoneVector;

/** The values of a pose channel: the location, scale, Euler angles and quaternion that the properties of the bone have at the time of the file */
class CTestChannel
{
    public:

    CTestChannel( const CORE::CString& name, Int32 rotationMode = 0 )
        : name( name ), rotationMode( rotationMode )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            loc[ c ] = 0.0f;
            scale[ c ] = 1.0f;
            eul[ c ] = 0.0f;
        }
        quat[ 0 ] = 1.0f; quat[ 1 ] = quat[ 2 ] = quat[ 3 ] = 0.0f;
    }

    CORE::CString name;
    Int32 rotationMode;
    Float32 loc[ 3 ];
    Float32 scale[ 3 ];
    Float32 eul[ 3 ];
    Float32 quat[ 4 ];
};

/** A shape key block: the positions of all vertices, its value and the facts of its slider */
class CTestKeyBlock
{
    public:

    CTestKeyBlock( const CORE::CString& name, const GUCEF::vector< Float32 >& positions, Float32 value = 0.0f )
        : name( name ), positions( positions ), value( value ), relative( 0 ), flag( 0 ), vertexGroup(), sliderMin( 0.0f ), sliderMax( 1.0f )
    {
    }

    CORE::CString name;
    GUCEF::vector< Float32 > positions;
    Float32 value;
    Int32 relative;
    Int32 flag;
    CORE::CString vertexGroup;
    Float32 sliderMin;
    Float32 sliderMax;
};

/*-------------------------------------------------------------------------*/

/** The FCurve of a curve spec with its sub blocks; the caller links it into a list or an array */
CTestStruct
MakeCurve( CTestBlendBuilder& builder, const CTestCurve& curve )
{
    CTestBlendFile& file = builder.File();
    const bool little = builder.GetOptions().isLittleEndian;
    GUCEF::vector< CTestStruct > triples;
    for ( size_t k=0; k<curve.keys.size(); ++k )
    {
        const CTestKey& key = curve.keys[ k ];
        const Float32 before = k > 0 ? key.frame - curve.keys[ k - 1 ].frame : 1.0f;
        const Float32 after = k + 1 < curve.keys.size() ? curve.keys[ k + 1 ].frame - key.frame : 1.0f;
        const Float32 f = curve.handleFraction;
        const Float32 vec[ 9 ] = { key.frame - before * f, key.value - key.slopeIn * before * f, 0.0f,
                                   key.frame, key.value, 0.0f,
                                   key.frame + after * f, key.value + key.slopeOut * after * f, 0.0f };
        CTestStruct triple( file.GetSdna(), "BezTriple", little );
        triple.Floats( "vec", vec, 9 ).Int( "ipo", key.interpolation );
        triples.push_back( triple );
    }
    CTestBytes path( little );
    path.Raw( reinterpret_cast< const UInt8* >( curve.path.C_String() ), (UInt32) curve.path.Length() + 1 );
    CTestStruct fcurve( file.GetSdna(), "FCurve", little );
    fcurve.Pointer( "rna_path", file.AddRaw( path ) ).Int( "array_index", curve.index ).Int( "totvert", (Int64) curve.keys.size() );
    fcurve.Pointer( "bezt", file.AddStructs( "DATA", triples ) );
    if ( 0 != curve.cycleBefore || 0 != curve.cycleAfter )
    {
        CTestStruct cycles( file.GetSdna(), "FMod_Cycles", little );
        cycles.Int( "before_mode", curve.cycleBefore ).Int( "after_mode", curve.cycleAfter );
        CTestStruct modifier( file.GetSdna(), "FModifier", little );
        modifier.Pointer( "data", file.AddStruct( "DATA", cycles ) );
        const UInt64 address = file.AddStruct( "DATA", modifier );
        fcurve.Pointer( "modifiers.first", address ).Pointer( "modifiers.last", address );
    }
    return fcurve;
}

/** An action of the kind before the layered actions: its curves are a list */
UInt64
AddLegacyAction( CTestBlendBuilder& builder, const CORE::CString& name, const TCurveVector& curves )
{
    CTestStruct action = builder.IdStruct( "bAction", "AC", name );
    GUCEF::vector< CTestStruct > items;
    for ( size_t c=0; c<curves.size(); ++c )
        items.push_back( MakeCurve( builder, curves[ c ] ) );
    UInt64 last = 0;
    const UInt64 first = builder.AddList( "DATA", items, last );
    action.Pointer( "curves.first", first ).Pointer( "curves.last", last );
    return builder.File().AddStruct( "AC", action );
}

/** An action with one layer with one keyframe strip, that has a channel bag per slot (the slots of 4.4 and 5.0, the bindings of the 4.2 build) */
UInt64
AddSlottedAction( CTestBlendBuilder& builder, const CORE::CString& name, const GUCEF::vector< CTestSlot >& slots )
{
    const bool isBinding = 402 == builder.GetOptions().version;
    const CORE::CString word = isBinding ? "binding" : "slot";
    CTestBlendFile& file = builder.File();
    const bool little = builder.GetOptions().isLittleEndian;
    const UInt32 pointerSize = builder.GetOptions().pointerSize;

    CTestBytes slotPointers( little ), bagPointers( little );
    for ( size_t s=0; s<slots.size(); ++s )
    {
        CTestStruct slot( file.GetSdna(), "ActionSlot", little );
        slot.Int( "handle", slots[ s ].handle ).Text( isBinding ? "name" : "identifier", slots[ s ].identifier );
        slotPointers.Pointer( file.AddStruct( "DATA", slot ), pointerSize );

        CTestBytes curvePointers( little );
        for ( size_t c=0; c<slots[ s ].curves.size(); ++c )
            curvePointers.Pointer( file.AddStruct( "DATA", MakeCurve( builder, slots[ s ].curves[ c ] ) ), pointerSize );
        CTestStruct bag( file.GetSdna(), "ActionChannelbag", little );
        bag.Int( word + "_handle", slots[ s ].handle ).Int( "fcurve_array_num", (Int64) slots[ s ].curves.size() ).Pointer( "fcurve_array", file.AddRaw( curvePointers ) );
        bagPointers.Pointer( file.AddStruct( "DATA", bag ), pointerSize );
    }
    CTestStruct data( file.GetSdna(), "ActionStripKeyframeData", little );
    data.Int( "channelbag_array_num", (Int64) slots.size() ).Pointer( "channelbag_array", file.AddRaw( bagPointers ) );
    CTestBytes dataPointers( little );
    dataPointers.Pointer( file.AddStruct( "DATA", data ), pointerSize );

    CTestStruct strip( file.GetSdna(), "ActionStrip", little );
    strip.Int( "data_index", 0 );
    CTestBytes stripPointers( little );
    stripPointers.Pointer( file.AddStruct( "DATA", strip ), pointerSize );
    CTestStruct layer( file.GetSdna(), "ActionLayer", little );
    layer.Int( "strip_array_num", 1 ).Pointer( "strip_array", file.AddRaw( stripPointers ) );
    CTestBytes layerPointers( little );
    layerPointers.Pointer( file.AddStruct( "DATA", layer ), pointerSize );

    CTestStruct action = builder.IdStruct( "bAction", "AC", name );
    action.Int( word + "_array_num", (Int64) slots.size() ).Pointer( word + "_array", file.AddRaw( slotPointers ) );
    action.Int( "layer_array_num", 1 ).Pointer( "layer_array", file.AddRaw( layerPointers ) );
    action.Int( "strip_keyframe_data_array_num", 1 ).Pointer( "strip_keyframe_data_array", file.AddRaw( dataPointers ) );
    return file.AddStruct( "AC", action );
}

/** The animation data of a datablock: the action it plays (with the slot or binding handle, for the files that have them) and its NLA strips */
UInt64
AddAnimData( CTestBlendBuilder& builder, UInt64 action, Int32 slot, const GUCEF::vector< CTestStrip >& strips = GUCEF::vector< CTestStrip >() )
{
    CTestBlendFile& file = builder.File();
    const bool little = builder.GetOptions().isLittleEndian;
    const UInt32 version = builder.GetOptions().version;
    CTestStruct animation( file.GetSdna(), "AnimData", little );
    animation.Pointer( "action", action );
    if ( version >= 402 )
        animation.Int( 402 == version ? "binding_handle" : "slot_handle", slot );
    if ( !strips.empty() )
    {
        GUCEF::vector< CTestStruct > items;
        for ( size_t s=0; s<strips.size(); ++s )
        {
            CTestStruct item( file.GetSdna(), "NlaStrip", little );
            item.Pointer( "act", strips[ s ].action ).Float( "start", strips[ s ].start ).Float( "end", strips[ s ].end );
            item.Float( "actstart", strips[ s ].actionStart ).Float( "actend", strips[ s ].actionEnd ).Float( "scale", 1.0 ).Float( "repeat", strips[ s ].repeat );
            item.Int( "type", strips[ s ].type ).Int( "blendmode", strips[ s ].blendMode ).Float( "influence", 1.0 ).Text( "name", strips[ s ].name );
            items.push_back( item );
        }
        UInt64 last = 0;
        const UInt64 first = builder.AddList( "DATA", items, last );
        CTestStruct track( file.GetSdna(), "NlaTrack", little );
        track.Pointer( "strips.first", first ).Pointer( "strips.last", last );
        GUCEF::vector< CTestStruct > tracks;
        tracks.push_back( track );
        const UInt64 firstTrack = builder.AddList( "DATA", tracks, last );
        animation.Pointer( "nla_tracks.first", firstTrack ).Pointer( "nla_tracks.last", last );
    }
    return file.AddStruct( "DATA", animation );
}

/** The bones as a tree of Bone structs and the armature that has the roots */
UInt64
AddArmature( CTestBlendBuilder& builder, const CORE::CString& name, const TBoneVector& bones )
{
    CTestBlendFile& file = builder.File();
    const bool little = builder.GetOptions().isLittleEndian;
    GUCEF::vector< UInt64 > addresses;
    for ( size_t b=0; b<bones.size(); ++b )
        addresses.push_back( file.NewAddress() );
    UInt64 firstRoot = 0, lastRoot = 0;
    for ( size_t b=0; b<bones.size(); ++b )
    {
        // the siblings and the children by the parent index
        Int32 previous = -1, next = -1, firstChild = -1, lastChild = -1;
        for ( size_t o=0; o<bones.size(); ++o )
        {
            if ( o < b && bones[ o ].parent == bones[ b ].parent )
                previous = (Int32) o;
            if ( o > b && bones[ o ].parent == bones[ b ].parent && next < 0 )
                next = (Int32) o;
            if ( bones[ o ].parent == (Int32) b )
            {
                if ( firstChild < 0 )
                    firstChild = (Int32) o;
                lastChild = (Int32) o;
            }
        }
        if ( bones[ b ].parent < 0 )
        {
            if ( 0 == firstRoot )
                firstRoot = addresses[ b ];
            lastRoot = addresses[ b ];
        }
        CTestStruct bone( file.GetSdna(), "Bone", little );
        bone.Text( "name", bones[ b ].name ).Floats( "arm_mat", bones[ b ].matrix, 16 ).Floats( "head", bones[ b ].head, 3 ).Float( "length", bones[ b ].length ).Int( "flag", bones[ b ].flag );
        bone.Pointer( "parent", bones[ b ].parent >= 0 ? addresses[ (size_t) bones[ b ].parent ] : 0 );
        bone.Pointer( "next", next >= 0 ? addresses[ (size_t) next ] : 0 ).Pointer( "prev", previous >= 0 ? addresses[ (size_t) previous ] : 0 );
        bone.Pointer( "childbase.first", firstChild >= 0 ? addresses[ (size_t) firstChild ] : 0 ).Pointer( "childbase.last", lastChild >= 0 ? addresses[ (size_t) lastChild ] : 0 );
        file.AddStruct( "DATA", bone, addresses[ b ] );
    }
    CTestStruct armature = builder.IdStruct( "bArmature", "AR", name );
    armature.Pointer( "bonebase.first", firstRoot ).Pointer( "bonebase.last", lastRoot );
    return file.AddStruct( "AR", armature );
}

/** The pose of an armature object: the channels with the values of the properties of their bones */
UInt64
AddPose( CTestBlendBuilder& builder, const GUCEF::vector< CTestChannel >& channels )
{
    CTestBlendFile& file = builder.File();
    const bool little = builder.GetOptions().isLittleEndian;
    GUCEF::vector< CTestStruct > items;
    for ( size_t c=0; c<channels.size(); ++c )
    {
        CTestStruct item( file.GetSdna(), "bPoseChannel", little );
        item.Text( "name", channels[ c ].name ).Int( "rotmode", channels[ c ].rotationMode );
        item.Floats( "loc", channels[ c ].loc, 3 ).Floats( "scale", channels[ c ].scale, 3 ).Floats( "eul", channels[ c ].eul, 3 ).Floats( "quat", channels[ c ].quat, 4 );
        items.push_back( item );
    }
    UInt64 last = 0;
    const UInt64 first = builder.AddList( "DATA", items, last );
    CTestStruct pose( file.GetSdna(), "bPose", little );
    pose.Pointer( "chanbase.first", first ).Pointer( "chanbase.last", last );
    return file.AddStruct( "DATA", pose );
}

/** The shape keys of a mesh: the Key block with the key blocks (the first is the reference), the animation data and the kind */
UInt64
AddKeys( CTestBlendBuilder& builder, const CORE::CString& name, const GUCEF::vector< CTestKeyBlock >& blocks, Int32 type, UInt64 animation )
{
    CTestBlendFile& file = builder.File();
    const bool little = builder.GetOptions().isLittleEndian;
    GUCEF::vector< CTestStruct > items;
    for ( size_t b=0; b<blocks.size(); ++b )
    {
        CTestBytes positions( little );
        for ( size_t p=0; p<blocks[ b ].positions.size(); ++p )
            positions.Float( blocks[ b ].positions[ p ] );
        CTestStruct item( file.GetSdna(), "KeyBlock", little );
        item.Text( "name", blocks[ b ].name ).Text( "vgroup", blocks[ b ].vertexGroup ).Float( "curval", blocks[ b ].value );
        item.Int( "relative", blocks[ b ].relative ).Int( "flag", blocks[ b ].flag ).Int( "totelem", (Int64) blocks[ b ].positions.size() / 3 );
        item.Float( "slidermin", blocks[ b ].sliderMin ).Float( "slidermax", blocks[ b ].sliderMax ).Pointer( "data", file.AddRaw( positions ) );
        items.push_back( item );
    }
    UInt64 last = 0;
    const UInt64 first = builder.AddList( "DATA", items, last );
    CTestStruct key = builder.IdStruct( "Key", "KE", name );
    key.Pointer( "block.first", first ).Pointer( "block.last", last ).Int( "type", type ).Pointer( "adt", animation );
    return file.AddStruct( "KE", key );
}

/*-------------------------------------------------------------------------*/

/** A file of rigs and animated objects: the objects that the test adds are the ones of the scene */
class CAnimFile
{
    public:

    CAnimFile( const CORE::CString& folder, UInt32 version = 402, ETestMeshLayout layout = MESHLAYOUT_ATTRIBUTE )
        : m_folder( folder )
        , m_builder( MakeOptions( version, layout ) )
        , m_objects()
    {
        MakeWorkFolder( folder );
    }

    CTestBlendBuilder& Builder( void ) { return m_builder; }

    /** An object of the scene */
    UInt64 AddObject( const CORE::CString& name, Int32 type = 0, UInt64 data = 0, UInt64 parent = 0 )
    {
        m_objects.push_back( m_builder.AddObject( name, type, data, parent ) );
        return m_objects.back();
    }

    /** Sets the animation data of an object */
    void Animate( UInt64 object, UInt64 animation )
    {
        m_builder.ObjectStruct( object ).Pointer( "adt", animation );
    }

    bool Import( CAssetScene& scene, CConversionReport& report )
    {
        CORE::CDynamicBuffer bytes;
        FinishScene( m_builder, m_objects, bytes );
        return WriteAndImport( m_folder, bytes, scene, report );
    }

    private:

    static CTestBlendOptions MakeOptions( UInt32 version, ETestMeshLayout layout )
    {
        CTestBlendOptions options;
        options.version = version;
        options.layout = layout;
        return options;
    }

    private:

    CORE::CString m_folder;
    CTestBlendBuilder m_builder;
    TAddressVector m_objects;
};

/*-------------------------------------------------------------------------*/

const CAssetAnimation*
FindClip( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t a=0; a<scene.animations.size(); ++a )
        if ( scene.animations[ a ].name == name )
            return &scene.animations[ a ];
    return GUCEF_NULL;
}

const CAssetAnimationChannel*
FindChannel( const CAssetAnimation& clip, Int32 node, TAnimationPath path )
{
    for ( size_t c=0; c<clip.channels.size(); ++c )
        if ( (Int32) clip.channels[ c ].targetNode == node && clip.channels[ c ].path == path )
            return &clip.channels[ c ];
    return GUCEF_NULL;
}

bool
ValuesNear( const CAssetAnimationChannel& channel, const Float32* expected, UInt32 count, Float32 tolerance = 1e-4f )
{
    if ( channel.values.size() != count )
        return false;
    for ( UInt32 v=0; v<count; ++v )
        if ( !Near( channel.values[ v ], expected[ v ], tolerance ) )
            return false;
    return true;
}

bool
TimesNear( const CAssetAnimationChannel& channel, const Float32* expected, UInt32 count, Float32 tolerance = 1e-4f )
{
    if ( channel.times.size() != count )
        return false;
    for ( UInt32 t=0; t<count; ++t )
        if ( !Near( channel.times[ t ], expected[ t ], tolerance ) )
            return false;
    return true;
}

/** The sub mesh vertices that a source vertex of the cube became: the ones at its position */
GUCEF::vector< UInt32 >
VerticesAt( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z )
{
    GUCEF::vector< UInt32 > found;
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        if ( Near( subMesh.positions[ v * 3 ], x ) && Near( subMesh.positions[ v * 3 + 1 ], y ) && Near( subMesh.positions[ v * 3 + 2 ], z ) )
            found.push_back( v );
    return found;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestBlendRigSkin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Armature: the bones are nodes below the armature node, the vertex groups of the deform bones are the weights and the skin has the joints and bind matrices, a child of a bone hangs below its node" )
    try
    {
        CAnimFile file( "rig" );
        CTestBlendBuilder& builder = file.Builder();

        // a chain of six deform bones along Y with a bone that does not deform
        TBoneVector bones;
        bones.push_back( CTestBone( "B0", -1, 0, 0, 0 ) );
        for ( Int32 b=1; b<6; ++b )
            bones.push_back( CTestBone( "B" + CORE::Int32ToString( b ), b - 1, 0, (Float32) b, 0 ) );
        bones.push_back( CTestBone( "Ctrl", 0, 1, 0, 0, 1.0f, BoneNoDeform ) );
        const UInt64 rig = file.AddObject( "Rig", 25, AddArmature( builder, "Armature", bones ) );
        const Float32 rigLocation[ 3 ] = { 2, 0, 0 }, noRotation[ 3 ] = { 0, 0, 0 }, one[ 3 ] = { 1, 1, 1 };
        builder.PlaceObject( rig, rigLocation, noRotation, 1, one );

        // the vertices 0 to 7 of the cube: one bone, two bones, all six bones, only a group that is no bone, and one bone again
        CTestMeshData cube = CTestMeshData::Cube();
        for ( Int32 g=0; g<6; ++g )
            cube.groupNames.push_back( "B" + CORE::Int32ToString( g ) );
        cube.groupNames.push_back( "Orphan" );
        cube.vertexWeights.assign( 8, GUCEF::vector< Float32 >( 7, 0.0f ) );
        cube.vertexWeights[ 0 ][ 0 ] = 1.0f;
        cube.vertexWeights[ 1 ][ 0 ] = 0.5f; cube.vertexWeights[ 1 ][ 1 ] = 0.5f;
        for ( UInt32 g=0; g<6; ++g )
            cube.vertexWeights[ 2 ][ g ] = 0.1f * (Float32) ( g + 1 );
        cube.vertexWeights[ 3 ][ 6 ] = 1.0f;
        for ( UInt32 v=4; v<8; ++v )
            cube.vertexWeights[ v ][ 5 ] = 1.0f;
        const UInt64 body = file.AddObject( "Body", 1, builder.AddMesh( "BodyMesh", cube ) );
        CTestStruct modifier( builder.File().GetSdna(), "ArmatureModifierData", builder.GetOptions().isLittleEndian );
        modifier.Int( "modifier.type", 8 ).Pointer( "object", rig );
        const UInt64 modifierAddress = builder.File().AddStruct( "DATA", modifier );
        builder.ObjectStruct( body ).Pointer( "modifiers.first", modifierAddress ).Pointer( "modifiers.last", modifierAddress );
        const UInt64 hat = file.AddObject( "Hat", 0, 0, rig );
        builder.ObjectStruct( hat ).Int( "partype", 7 ).Text( "parsubstr", "B1" );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        // the bones below the armature node, at the places of their heads
        const Int32 rigNode = scene.FindNode( "Rig" ), b1 = scene.FindNode( "B1" ), b5 = scene.FindNode( "B5" ), ctrl = scene.FindNode( "Ctrl" );
        REQUIRE( rigNode >= 0 && b1 >= 0 && b5 >= 0 && ctrl >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "B0" ) ].parent == rigNode && scene.nodes[ (size_t) b1 ].parent == scene.FindNode( "B0" ) && scene.nodes[ (size_t) ctrl ].parent == scene.FindNode( "B0" ) );
        const MATH::TFloat32Matrix4D boneWorld = scene.GetWorldMatrix( (UInt32) b1 );
        ASSERT_TRUE( Near( boneWorld( 0, 3 ), 2.0f ) && Near( boneWorld( 1, 3 ), 1.0f ) && Near( boneWorld( 2, 3 ), 0.0f ) );

        // the child of the bone hangs below the node of the bone, at the tail of the bone
        const Int32 hatNode = scene.FindNode( "Hat" );
        REQUIRE( hatNode >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) hatNode ].parent == b1 && Near( scene.nodes[ (size_t) hatNode ].transform.position.y, 1.0f ) );

        // the skin: the six deform bones in the order of the tree, and bind matrices that take the mesh to the bones
        const Int32 bodyNode = scene.FindNode( "Body" );
        REQUIRE( bodyNode >= 0 && scene.nodes[ (size_t) bodyNode ].skin >= 0 && 1 == scene.skins.size() );
        const CAssetSkin& skin = scene.skins[ (size_t) scene.nodes[ (size_t) bodyNode ].skin ];
        REQUIRE( 6 == skin.joints.size() && 6 == skin.inverseBindMatrices.size() );
        ASSERT_TRUE( (Int32) skin.joints[ 1 ] == b1 && (Int32) skin.joints[ 5 ] == b5 && (Int32) skin.skeletonRoot == rigNode );
        const MATH::TFloat32Matrix4D bind = scene.GetWorldMatrix( skin.joints[ 1 ] ) * skin.inverseBindMatrices[ 1 ];
        ASSERT_TRUE( Near( bind( 0, 0 ), 1.0f ) && Near( bind( 1, 1 ), 1.0f ) && Near( bind( 0, 3 ), 0.0f ) && Near( bind( 1, 3 ), 0.0f ) );

        // the weights: the vertex with six bones keeps all six, strongest first and summing to 1
        REQUIRE( scene.nodes[ (size_t) bodyNode ].mesh >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ (size_t) scene.nodes[ (size_t) bodyNode ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 6 == subMesh.influencesPerVertex );
        UInt32 six = 0, none = 0, strongestOk = 0;
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            Float32 sum = 0.0f;
            UInt32 nonZero = 0;
            for ( UInt32 i=0; i<6; ++i )
            {
                const Float32 weight = subMesh.weights[ v * 6 + i ];
                sum += weight;
                nonZero += weight > 0.0f ? 1 : 0;
            }
            none += 0 == nonZero ? 1 : 0;
            if ( 6 == nonZero )
            {
                ++six;
                strongestOk += subMesh.joints[ v * 6 ] == 5 && Near( subMesh.weights[ v * 6 ], 0.6f / 2.1f ) && Near( sum, 1.0f ) ? 1 : 0;
            }
            else
            if ( nonZero > 0 )
                ASSERT_TRUE( Near( sum, 1.0f ) );
        }
        ASSERT_TRUE( 3 == six && 3 == strongestOk && 3 == none );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "no weight on a deform bone" ) );
        ASSERT_FALSE( ReportHasItem( report, REPORTITEM_SKIPPED, "armature" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendShapeKeys( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shape keys: relative keys are morph targets with their vertex group scale, value and muting, their sliders are in the extras, the value curve is a weights channel, absolute keys are reported" )
    try
    {
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CAnimFile file( 0 == variant ? "shapekeys" : "shapekeysabsolute" );
            CTestBlendBuilder& builder = file.Builder();
            builder.SetFrameRate( 24, 1.0f );
            const CTestMeshData cube = CTestMeshData::Cube();

            GUCEF::vector< Float32 > smile = cube.positions, frown = cube.positions;
            smile[ 0 ] += 0.5f;            // the vertex 0 moves along X
            smile[ 4 ] += 1.0f;            // the vertex 1 moves along Y
            frown[ 8 ] += 2.0f;            // the vertex 2 moves along Z
            GUCEF::vector< CTestKeyBlock > blocks;
            blocks.push_back( CTestKeyBlock( "Basis", cube.positions ) );
            blocks.push_back( CTestKeyBlock( "Smile", smile, 0.25f ) );
            blocks.back().vertexGroup = "Mask";
            blocks.back().sliderMax = 1.5f;
            blocks.push_back( CTestKeyBlock( "Frown", frown, 0.8f ) );
            blocks.back().flag = 1;                                    // muted

            TCurveVector curves;
            curves.push_back( CTestCurve( "key_blocks[\"Smile\"].value", 0 ).Key( 1, 0 ).Key( 25, 1 ) );
            const UInt64 action = AddLegacyAction( builder, "Blink", curves );
            const UInt64 keys = AddKeys( builder, "Key", blocks, 0 == variant ? 1 : 0, AddAnimData( builder, action, 0 ) );

            CTestMeshData shaped = cube;
            shaped.key = keys;
            shaped.groupNames.push_back( "Mask" );
            shaped.vertexWeights.assign( 8, GUCEF::vector< Float32 >( 1, 0.0f ) );
            shaped.vertexWeights[ 0 ][ 0 ] = 0.5f;
            shaped.vertexWeights[ 1 ][ 0 ] = 1.0f;
            file.AddObject( "Face", 1, builder.AddMesh( "FaceMesh", shaped ) );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            const Int32 face = scene.FindNode( "Face" );
            REQUIRE( face >= 0 && scene.nodes[ (size_t) face ].mesh >= 0 );
            const CAssetSubMesh& subMesh = scene.meshes[ (size_t) scene.nodes[ (size_t) face ].mesh ].subMeshes[ 0 ];

            if ( 1 == variant )
            {
                ASSERT_TRUE( subMesh.morphTargets.empty() && ReportHasItem( report, REPORTITEM_SKIPPED, "absolute" ) );
                continue;
            }
            REQUIRE( 2 == subMesh.morphTargets.size() );
            const CAssetMorphTarget& smileTarget = subMesh.morphTargets[ 0 ];
            const CAssetMorphTarget& frownTarget = subMesh.morphTargets[ 1 ];
            ASSERT_TRUE( "Smile" == smileTarget.name && "Frown" == frownTarget.name );
            ASSERT_TRUE( Near( smileTarget.defaultWeight, 0.25f ) && Near( frownTarget.defaultWeight, 0.0f ) );

            // the vertex 0 moves 0.5 and has the weight 0.5 in the group, the vertex 1 moves 1 with the weight 1; the other key has no group
            Float32 largestX = 0.0f, largestY = 0.0f, largestZ = 0.0f;
            for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            {
                largestX = fabsf( smileTarget.positionDeltas[ v * 3 ] ) > largestX ? fabsf( smileTarget.positionDeltas[ v * 3 ] ) : largestX;
                largestY = fabsf( smileTarget.positionDeltas[ v * 3 + 1 ] ) > largestY ? fabsf( smileTarget.positionDeltas[ v * 3 + 1 ] ) : largestY;
                largestZ = fabsf( frownTarget.positionDeltas[ v * 3 + 2 ] ) > largestZ ? fabsf( frownTarget.positionDeltas[ v * 3 + 2 ] ) : largestZ;
            }
            ASSERT_TRUE( Near( largestX, 0.25f ) && Near( largestY, 1.0f ) && Near( largestZ, 2.0f ) );

            // the sliders and the muting are facts of the node
            const CORE::CDataNode* list = scene.nodes[ (size_t) face ].extras.FindChild( "shapeKeys" );
            REQUIRE( GUCEF_NULL != list );
            const CORE::CDataNode::TConstDataNodeSet items = list->FindChildrenOfType( "shapeKey" );
            ASSERT_TRUE( 2 == items.size() );
            bool hasSmile = false, hasMuted = false;
            for ( CORE::CDataNode::TConstDataNodeSet::const_iterator i = items.begin(); i != items.end(); ++i )
            {
                hasSmile = hasSmile || ( "Smile" == (*i)->GetAttributeValue( "name" ).AsString() && Near( (*i)->GetAttributeValue( "max" ).AsFloat32(), 1.5f ) && "Mask" == (*i)->GetAttributeValue( "vertexGroup" ).AsString() );
                hasMuted = hasMuted || ( "Frown" == (*i)->GetAttributeValue( "name" ).AsString() && (*i)->GetAttributeValue( "muted" ).AsBool() );
            }
            ASSERT_TRUE( hasSmile && hasMuted );

            // the value curve: one weights channel on the node of the mesh, by the name of the key
            const CAssetAnimation* clip = FindClip( scene, "Blink" );
            REQUIRE( GUCEF_NULL != clip );
            const CAssetAnimationChannel* weights = FindChannel( *clip, face, ANIMATIONPATH_WEIGHTS );
            REQUIRE( GUCEF_NULL != weights && 1 == weights->targetNames.size() );
            const Float32 times[ 2 ] = { 0.0f, 1.0f }, values[ 2 ] = { 0.0f, 1.0f };
            ASSERT_TRUE( "Smile" == weights->targetNames[ 0 ] && TimesNear( *weights, times, 2 ) && ValuesNear( *weights, values, 2 ) );
            ASSERT_TRUE( ANIMATIONINTERPOLATION_LINEAR == weights->interpolation && !clip->sampled );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendModifiersOnRiggedMeshes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Modifiers on a skinned and morphed mesh: the mirror copy has the joints of the other side and the mirrored morph deltas, the array copies keep the weights, the displace moves the rest pose, the subdivision is reported" )
    try
    {
        CAnimFile file( "riggedmodifiers" );
        CTestBlendBuilder& builder = file.Builder();
        TBoneVector bones;
        bones.push_back( CTestBone( "arm.L", -1, 2, 0, 0 ) );
        bones.push_back( CTestBone( "arm.R", -1, -2, 0, 0 ) );
        const UInt64 rig = file.AddObject( "Rig", 25, AddArmature( builder, "Armature", bones ) );

        // a cube at x = 2 that arm.L deforms, with a shape key that moves the vertex 0 along x
        CTestMeshData cube = CTestMeshData::Cube();
        for ( size_t v=0; v+2<cube.positions.size(); v+=3 )
            cube.positions[ v ] += 2.0f;
        GUCEF::vector< Float32 > lifted = cube.positions;
        lifted[ 0 ] += 0.5f;
        GUCEF::vector< CTestKeyBlock > blocks;
        blocks.push_back( CTestKeyBlock( "Basis", cube.positions ) );
        blocks.push_back( CTestKeyBlock( "Lift", lifted, 0.0f ) );
        cube.key = AddKeys( builder, "Key", blocks, 1, 0 );
        cube.groupNames.push_back( "arm.L" );
        cube.groupNames.push_back( "arm.R" );
        cube.vertexWeights.assign( 8, GUCEF::vector< Float32 >( 2, 0.0f ) );
        for ( UInt32 v=0; v<8; ++v )
            cube.vertexWeights[ v ][ 0 ] = 1.0f;
        const UInt64 meshData = builder.AddMesh( "ArmMesh", cube );

        const char* const names[ 4 ] = { "Mirrored", "MirroredGroups", "Arrayed", "Subdivided" };
        for ( UInt32 o=0; o<4; ++o )
        {
            const UInt64 body = file.AddObject( names[ o ], 1, meshData );
            CTestStruct armature( builder.File().GetSdna(), "ArmatureModifierData", builder.GetOptions().isLittleEndian );
            armature.Int( "modifier.type", 8 ).Int( "modifier.mode", 3 ).Pointer( "object", rig );
            builder.AddObjectModifier( body, armature );
            if ( 0 == o || 1 == o )
            {
                CTestStruct mirror( builder.File().GetSdna(), "MirrorModifierData", builder.GetOptions().isLittleEndian );
                mirror.Int( "modifier.type", 5 ).Int( "modifier.mode", 3 ).Int( "flag", 0 == o ? ( 1 << 3 ) : ( ( 1 << 3 ) | ( 1 << 6 ) ) );
                builder.AddObjectModifier( body, mirror );
            }
            else
            if ( 2 == o )
            {
                CTestStruct array( builder.File().GetSdna(), "ArrayModifierData", builder.GetOptions().isLittleEndian );
                const Float32 offset[ 3 ] = { 0.0f, 3.0f, 0.0f };
                array.Int( "modifier.type", 12 ).Int( "modifier.mode", 3 ).Int( "offset_type", 1 ).Int( "count", 2 ).Floats( "offset", offset, 3 );
                builder.AddObjectModifier( body, array );
            }
            else
            {
                CTestStruct subsurf( builder.File().GetSdna(), "SubsurfModifierData", builder.GetOptions().isLittleEndian );
                subsurf.Int( "modifier.type", 1 ).Int( "modifier.mode", 3 ).Int( "levels", 1 ).Int( "renderLevels", 1 );
                builder.AddObjectModifier( body, subsurf );
            }
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        for ( UInt32 o=0; o<3; ++o )
        {
            const Int32 node = scene.FindNode( names[ o ] );
            REQUIRE( node >= 0 && scene.nodes[ (size_t) node ].mesh >= 0 );
            const CAssetSubMesh& sub = scene.meshes[ (size_t) scene.nodes[ (size_t) node ].mesh ].subMeshes[ 0 ];
            REQUIRE( 0 == sub.GetVertexCount() % 2 && sub.GetVertexCount() > 0 && sub.IsSkinned() && 1 == sub.morphTargets.size() );
            const UInt32 half = sub.GetVertexCount() / 2;
            const UInt32 per = sub.influencesPerVertex;
            REQUIRE( sub.joints.size() == 2 * (size_t) half * per && sub.morphTargets[ 0 ].positionDeltas.size() == 2 * (size_t) half * 3 );
            // the first copy keeps the weights of arm.L; the copy of a mirror that flips groups has arm.R
            const UInt32 leftJoint = sub.joints[ 0 ];
            const UInt32 copyJoint = sub.joints[ (size_t) half * per ];
            ASSERT_TRUE( Near( sub.weights[ (size_t) half * per ], 1.0f ) );
            ASSERT_TRUE( 1 == o ? copyJoint != leftJoint : copyJoint == leftJoint );
            // the delta of the vertex 0 is +0.5 along x; the copy of the mirror has -0.5, the copy of the array +0.5
            const Float32 copyDelta = sub.morphTargets[ 0 ].positionDeltas[ (size_t) half * 3 ];
            ASSERT_TRUE( Near( sub.morphTargets[ 0 ].positionDeltas[ 0 ], 2 == o ? 0.5f : 0.5f ) );
            ASSERT_TRUE( Near( copyDelta, 2 == o ? 0.5f : -0.5f ) );
            ASSERT_TRUE( 2 == o ? Near( sub.positions[ (size_t) half * 3 + 1 ], sub.positions[ 1 ] + 3.0f ) : Near( sub.positions[ (size_t) half * 3 ], -sub.positions[ 0 ] ) );
        }

        // the subdivision has no rule for weights that follow new vertices: the mesh keeps its skin and morph targets and the modifier is named
        const Int32 subdivided = scene.FindNode( "Subdivided" );
        REQUIRE( subdivided >= 0 && scene.nodes[ (size_t) subdivided ].mesh >= 0 );
        const CAssetSubMesh& base = scene.meshes[ (size_t) scene.nodes[ (size_t) subdivided ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 24 == base.GetVertexCount() && base.IsSkinned() && ReportHasItem( report, REPORTITEM_SKIPPED, "no rule for the joint weights" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendObjectAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Object animation: the keys of location and scale curves are kept, rotation in Euler and axis angle modes is sampled to quaternions, quaternion keys are kept, the scene frame rate sets the times" )
    try
    {
        // a file of the generation before the layered actions
        CAnimFile file( "objectanimation", 300, MESHLAYOUT_POLYGON );
        CTestBlendBuilder& builder = file.Builder();
        builder.SetFrameRate( 30, 1.0f );

        const UInt64 mover = file.AddObject( "Mover" );
        TCurveVector curves;
        curves.push_back( CTestCurve( "location", 0 ).Key( 1, 0 ).Key( 11, 5 ).Key( 21, 5 ) );
        curves.push_back( CTestCurve( "location", 1 ).Key( 1, 0 ).Key( 11, 1 ).Key( 21, 2 ) );
        curves.push_back( CTestCurve( "rotation_euler", 2 ).Key( 1, 0 ).Key( 11, Pi / 2.0f ) );
        curves.push_back( CTestCurve( "scale", 0 ).Key( 1, 1, InterpolationConstant ).Key( 11, 2, InterpolationConstant ) );
        file.Animate( mover, AddAnimData( builder, AddLegacyAction( builder, "Move", curves ), 0 ) );

        // the Euler order ZYX: the last frame of the curve is the static rotation of the reference object
        const Float32 angles[ 3 ] = { Pi / 2.0f, 0.0f, Pi / 2.0f }, zeroAngles[ 3 ] = { 0.0f, 0.0f, Pi / 2.0f }, noLocation[ 3 ] = { 0, 0, 0 }, one[ 3 ] = { 1, 1, 1 };
        const UInt64 zyx = file.AddObject( "Zyx" );
        builder.PlaceObject( zyx, noLocation, zeroAngles, 6, one );
        TCurveVector zyxCurves;
        zyxCurves.push_back( CTestCurve( "rotation_euler", 0 ).Key( 1, 0 ).Key( 3, Pi / 2.0f ) );
        file.Animate( zyx, AddAnimData( builder, AddLegacyAction( builder, "ZyxMove", zyxCurves ), 0 ) );
        const UInt64 reference = file.AddObject( "ZyxReference" );
        builder.PlaceObject( reference, noLocation, angles, 6, one );

        // quaternion keys of two of the four components
        const UInt64 quat = file.AddObject( "Quat" );
        TCurveVector quatCurves;
        quatCurves.push_back( CTestCurve( "rotation_quaternion", 0 ).Key( 1, 1 ).Key( 5, 0.70710678f ) );
        quatCurves.push_back( CTestCurve( "rotation_quaternion", 1 ).Key( 1, 0 ).Key( 5, 0.70710678f ) );
        file.Animate( quat, AddAnimData( builder, AddLegacyAction( builder, "QuatMove", quatCurves ), 0 ) );
        const Float32 quaternion[ 4 ] = { 1, 0, 0, 0 };
        builder.PlaceObject( quat, noLocation, quaternion, 0, one );

        // axis angle about Z
        const UInt64 axis = file.AddObject( "Axis" );
        const Float32 axisZ[ 3 ] = { 0, 0, 1 };
        builder.PlaceObject( axis, noLocation, axisZ, -1, one );
        builder.ObjectStruct( axis ).Floats( "rotAxis", axisZ, 3 );
        TCurveVector axisCurves;
        axisCurves.push_back( CTestCurve( "rotation_axis_angle", 0 ).Key( 1, 0 ).Key( 5, Pi ) );
        file.Animate( axis, AddAnimData( builder, AddLegacyAction( builder, "AxisMove", axisCurves ), 0 ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetAnimation* move = FindClip( scene, "Move" );
        REQUIRE( GUCEF_NULL != move && 4 == scene.animations.size() );
        const Int32 moverNode = scene.FindNode( "Mover" );
        ASSERT_TRUE( Near( move->frameRate, 30.0f ) && Near( move->firstFrame, 1.0f ) && Near( move->lastFrame, 21.0f ) && !move->loop && move->sampled );

        const CAssetAnimationChannel* translation = FindChannel( *move, moverNode, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != translation );
        const Float32 times[ 3 ] = { 0.0f, 10.0f / 30.0f, 20.0f / 30.0f }, positions[ 9 ] = { 0, 0, 0, 5, 1, 0, 5, 2, 0 };
        ASSERT_TRUE( ANIMATIONINTERPOLATION_LINEAR == translation->interpolation && TimesNear( *translation, times, 3 ) && ValuesNear( *translation, positions, 9 ) );

        const CAssetAnimationChannel* scaling = FindChannel( *move, moverNode, ANIMATIONPATH_SCALE );
        REQUIRE( GUCEF_NULL != scaling );
        const Float32 scaleTimes[ 2 ] = { 0.0f, 10.0f / 30.0f }, scales[ 6 ] = { 1, 1, 1, 2, 1, 1 };
        ASSERT_TRUE( ANIMATIONINTERPOLATION_STEP == scaling->interpolation && TimesNear( *scaling, scaleTimes, 2 ) && ValuesNear( *scaling, scales, 6 ) );

        // the Euler angle is sampled at every whole frame: 45 degrees about Z halfway
        const CAssetAnimationChannel* rotation = FindChannel( *move, moverNode, ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != rotation && 11 == rotation->times.size() && 44 == rotation->values.size() );
        ASSERT_TRUE( ANIMATIONINTERPOLATION_LINEAR == rotation->interpolation && Near( rotation->times[ 5 ], 5.0f / 30.0f ) );
        ASSERT_TRUE( Near( rotation->values[ 5 * 4 + 2 ], 0.3826834f, 1e-4f ) && Near( rotation->values[ 5 * 4 + 3 ], 0.9238795f, 1e-4f ) && Near( rotation->values[ 3 ], 1.0f ) );

        // the order ZYX at its last frame is the node of the object that has that rotation
        const CAssetAnimation* zyxClip = FindClip( scene, "ZyxMove" );
        REQUIRE( GUCEF_NULL != zyxClip );
        const CAssetAnimationChannel* zyxRotation = FindChannel( *zyxClip, scene.FindNode( "Zyx" ), ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != zyxRotation && 3 == zyxRotation->times.size() );
        const MATH::TFloat32Quaternion expected = scene.nodes[ (size_t) scene.FindNode( "ZyxReference" ) ].transform.rotation;
        const Float32 sign = zyxRotation->values[ 8 ] * expected.x + zyxRotation->values[ 9 ] * expected.y + zyxRotation->values[ 10 ] * expected.z + zyxRotation->values[ 11 ] * expected.w < 0.0f ? -1.0f : 1.0f;
        ASSERT_TRUE( Near( sign * zyxRotation->values[ 8 ], expected.x, 1e-4f ) && Near( sign * zyxRotation->values[ 9 ], expected.y, 1e-4f ) &&
                     Near( sign * zyxRotation->values[ 10 ], expected.z, 1e-4f ) && Near( sign * zyxRotation->values[ 11 ], expected.w, 1e-4f ) );

        // quaternion curves are keys: two keys of (x, y, z, w), not sampled
        const CAssetAnimation* quatClip = FindClip( scene, "QuatMove" );
        REQUIRE( GUCEF_NULL != quatClip && !quatClip->sampled );
        const CAssetAnimationChannel* quatChannel = FindChannel( *quatClip, scene.FindNode( "Quat" ), ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != quatChannel );
        const Float32 quatTimes[ 2 ] = { 0.0f, 4.0f / 30.0f }, quatValues[ 8 ] = { 0, 0, 0, 1, 0.70710678f, 0, 0, 0.70710678f };
        ASSERT_TRUE( TimesNear( *quatChannel, quatTimes, 2 ) && ValuesNear( *quatChannel, quatValues, 8 ) );

        // axis angle: the angle runs to 180 degrees about Z, five samples
        const CAssetAnimation* axisClip = FindClip( scene, "AxisMove" );
        REQUIRE( GUCEF_NULL != axisClip );
        const CAssetAnimationChannel* axisChannel = FindChannel( *axisClip, scene.FindNode( "Axis" ), ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != axisChannel && 5 == axisChannel->times.size() );
        ASSERT_TRUE( Near( fabsf( axisChannel->values[ 4 * 4 + 2 ] ), 1.0f, 1e-4f ) && Near( axisChannel->values[ 4 * 4 + 3 ], 0.0f, 1e-3f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendBezierAndCycles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Curves: Bezier segments with handles at a third of the segment are cubic spline keys with tangents per second, other handles are sampled, a Cycles modifier loops the clip, what glTF cannot say is reported" )
    try
    {
        CAnimFile file( "curves", 300, MESHLAYOUT_POLYGON );
        CTestBlendBuilder& builder = file.Builder();

        // slope 2 per frame out of the first key and 1 per frame into the second: 48 and 24 per second at 24 frames per second
        const UInt64 spline = file.AddObject( "Spline" );
        TCurveVector splineCurves;
        splineCurves.push_back( CTestCurve( "location", 0 ).Key( 1, 0, InterpolationBezier, 0, 2 ).Key( 11, 10, InterpolationBezier, 1, 0 ) );
        file.Animate( spline, AddAnimData( builder, AddLegacyAction( builder, "Spline", splineCurves ), 0 ) );

        // handles at half of the segment: the curve is not a Hermite spline of its keys
        const UInt64 skewed = file.AddObject( "Skewed" );
        TCurveVector skewedCurves;
        skewedCurves.push_back( CTestCurve( "location", 0 ).Handles( 0.5f ).Key( 1, 0, InterpolationBezier ).Key( 11, 10, InterpolationBezier ) );
        file.Animate( skewed, AddAnimData( builder, AddLegacyAction( builder, "Skewed", skewedCurves ), 0 ) );

        // repeated, repeated with an offset, one way only, and an easing mode
        const UInt64 cycled = file.AddObject( "Cycled" );
        TCurveVector cycledCurves;
        cycledCurves.push_back( CTestCurve( "location", 0 ).Key( 1, 0 ).Key( 5, 4 ).Cycles( 1, 1 ) );
        file.Animate( cycled, AddAnimData( builder, AddLegacyAction( builder, "Cycled", cycledCurves ), 0 ) );
        const UInt64 offset = file.AddObject( "Offset" );
        TCurveVector offsetCurves;
        offsetCurves.push_back( CTestCurve( "location", 0 ).Key( 1, 0 ).Key( 5, 4 ).Cycles( 2, 2 ) );
        file.Animate( offset, AddAnimData( builder, AddLegacyAction( builder, "Offset", offsetCurves ), 0 ) );
        const UInt64 plain = file.AddObject( "Plain" );
        TCurveVector plainCurves;
        plainCurves.push_back( CTestCurve( "location", 0 ).Key( 1, 0 ).Key( 5, 4 ).Cycles( 0, 1 ) );
        plainCurves.push_back( CTestCurve( "location", 1 ).Key( 1, 0, 3 ).Key( 5, 4 ) );
        file.Animate( plain, AddAnimData( builder, AddLegacyAction( builder, "Plain", plainCurves ), 0 ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetAnimation* splineClip = FindClip( scene, "Spline" );
        REQUIRE( GUCEF_NULL != splineClip );
        const CAssetAnimationChannel* channel = FindChannel( *splineClip, scene.FindNode( "Spline" ), ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != channel && ANIMATIONINTERPOLATION_CUBICSPLINE == channel->interpolation && !splineClip->sampled );
        // per key the in tangent, the value and the out tangent
        const Float32 splineTimes[ 2 ] = { 0.0f, 10.0f / 24.0f }, splineValues[ 18 ] = { 0,0,0, 0,0,0, 48,0,0,   24,0,0, 10,0,0, 0,0,0 };
        ASSERT_TRUE( TimesNear( *channel, splineTimes, 2 ) && ValuesNear( *channel, splineValues, 18 ) );

        const CAssetAnimation* skewedClip = FindClip( scene, "Skewed" );
        REQUIRE( GUCEF_NULL != skewedClip );
        const CAssetAnimationChannel* skewedChannel = FindChannel( *skewedClip, scene.FindNode( "Skewed" ), ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != skewedChannel );
        ASSERT_TRUE( skewedClip->sampled && ANIMATIONINTERPOLATION_LINEAR == skewedChannel->interpolation && 11 == skewedChannel->times.size() && 33 == skewedChannel->values.size() );
        ASSERT_TRUE( Near( skewedChannel->values[ 0 ], 0.0f ) && Near( skewedChannel->values[ 30 ], 10.0f ) );

        const CAssetAnimation* cycledClip = FindClip( scene, "Cycled" );
        REQUIRE( GUCEF_NULL != cycledClip );
        ASSERT_TRUE( cycledClip->loop && !splineClip->loop );
        const CAssetAnimation* offsetClip = FindClip( scene, "Offset" );
        REQUIRE( GUCEF_NULL != offsetClip );
        ASSERT_TRUE( offsetClip->loop && ReportHasItem( report, REPORTITEM_APPROXIMATION, "offsets or mirrors" ) );

        // a repetition in one direction is not a loop; the easing curve is reported
        const CAssetAnimation* plainClip = FindClip( scene, "Plain" );
        REQUIRE( GUCEF_NULL != plainClip );
        ASSERT_TRUE( !plainClip->loop && ReportHasItem( report, REPORTITEM_APPROXIMATION, "one direction only" ) && ReportHasItem( report, REPORTITEM_APPROXIMATION, "easing" ) );
        ASSERT_TRUE( plainClip->sampled );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendBoneAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bone animation: pose bone curves drive the node of the bone relative to its rest pose, actions that no object plays are found through their bone names, curves that are not exported are reported" )
    try
    {
        CAnimFile file( "boneanimation", 300, MESHLAYOUT_POLYGON );
        CTestBlendBuilder& builder = file.Builder();

        // Tilt has a rest pose that is turned 90 degrees about Z
        const Float32 turned[ 9 ] = { 0, 1, 0, -1, 0, 0, 0, 0, 1 };
        TBoneVector bones;
        bones.push_back( CTestBone( "Root", -1, 0, 0, 0 ) );
        bones.push_back( CTestBone( "Mid", 0, 0, 1, 0 ) );
        bones.push_back( CTestBone( "Tilt", 1, 0, 2, 0 ).Rotate( turned ) );
        const UInt64 rig = file.AddObject( "Rig", 25, AddArmature( builder, "Armature", bones ) );
        GUCEF::vector< CTestChannel > channels;
        channels.push_back( CTestChannel( "Root" ) );
        channels.push_back( CTestChannel( "Mid" ) );
        channels.push_back( CTestChannel( "Tilt" ) );
        builder.ObjectStruct( rig ).Pointer( "pose", AddPose( builder, channels ) );

        TCurveVector curves;
        curves.push_back( CTestCurve( "pose.bones[\"Mid\"].location", 1 ).Key( 1, 0 ).Key( 11, 0.5f ) );
        curves.push_back( CTestCurve( "pose.bones[\"Mid\"].rotation_quaternion", 0 ).Key( 1, 1 ).Key( 11, 0.70710678f ) );
        curves.push_back( CTestCurve( "pose.bones[\"Mid\"].rotation_quaternion", 1 ).Key( 1, 0 ).Key( 11, 0.70710678f ) );
        curves.push_back( CTestCurve( "pose.bones[\"Tilt\"].location", 0 ).Key( 1, 1 ).Key( 11, 1 ) );
        curves.push_back( CTestCurve( "pose.bones[\"Tilt\"].rotation_quaternion", 0 ).Key( 1, 1 ).Key( 11, 0.70710678f ) );
        curves.push_back( CTestCurve( "pose.bones[\"Tilt\"].rotation_quaternion", 1 ).Key( 1, 0 ).Key( 11, 0.70710678f ) );
        curves.push_back( CTestCurve( "hide_viewport", 0 ).Key( 1, 0 ).Key( 11, 1 ) );
        file.Animate( rig, AddAnimData( builder, AddLegacyAction( builder, "Pose", curves ), 0 ) );

        // actions that nothing plays: one names a bone of the rig, one a bone that no rig has
        TCurveVector spare;
        spare.push_back( CTestCurve( "pose.bones[\"Mid\"].scale", 0 ).Key( 1, 1 ).Key( 5, 2 ) );
        AddLegacyAction( builder, "Spare", spare );
        TCurveVector lost;
        lost.push_back( CTestCurve( "pose.bones[\"Nobody\"].location", 0 ).Key( 1, 0 ).Key( 5, 1 ) );
        AddLegacyAction( builder, "Lost", lost );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const Int32 mid = scene.FindNode( "Mid" ), tilt = scene.FindNode( "Tilt" );
        REQUIRE( mid >= 0 && tilt >= 0 );
        const CAssetAnimation* pose = FindClip( scene, "Pose" );
        REQUIRE( GUCEF_NULL != pose && !pose->sampled );

        // the rest location of Mid is (0, 1, 0): the animated location is added to it
        const CAssetAnimationChannel* midMove = FindChannel( *pose, mid, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != midMove );
        const Float32 midValues[ 6 ] = { 0, 1, 0, 0, 1.5f, 0 }, midTimes[ 2 ] = { 0.0f, 10.0f / 24.0f };
        ASSERT_TRUE( TimesNear( *midMove, midTimes, 2 ) && ValuesNear( *midMove, midValues, 6 ) );
        const CAssetAnimationChannel* midTurn = FindChannel( *pose, mid, ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != midTurn );
        const Float32 midTurnValues[ 8 ] = { 0, 0, 0, 1, 0.70710678f, 0, 0, 0.70710678f };
        ASSERT_TRUE( ValuesNear( *midTurn, midTurnValues, 8 ) );

        // Tilt: location along its own X axis, which is the Y axis of its parent; the rotation is the rest rotation times the pose rotation
        const CAssetAnimationChannel* tiltMove = FindChannel( *pose, tilt, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != tiltMove );
        const Float32 tiltValues[ 6 ] = { 0, 2, 0, 0, 2, 0 };
        ASSERT_TRUE( ValuesNear( *tiltMove, tiltValues, 6 ) );
        const CAssetAnimationChannel* tiltTurn = FindChannel( *pose, tilt, ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != tiltTurn );
        const MATH::TFloat32Quaternion rest = scene.nodes[ (size_t) tilt ].transform.rotation;
        const MATH::TFloat32Quaternion posed = rest * MATH::TFloat32Quaternion::FromXYZW( 0.70710678f, 0.0f, 0.0f, 0.70710678f );
        const Float32 tiltTurnValues[ 8 ] = { rest.x, rest.y, rest.z, rest.w, posed.x, posed.y, posed.z, posed.w };
        ASSERT_TRUE( ValuesNear( *tiltTurn, tiltTurnValues, 8 ) );
        ASSERT_TRUE( 4 == pose->channels.size() && ReportHasItem( report, REPORTITEM_SKIPPED, "hide_viewport" ) );

        // the action that nothing plays is found through the bone name; the other is reported
        const CAssetAnimation* spareClip = FindClip( scene, "Spare" );
        REQUIRE( GUCEF_NULL != spareClip );
        const CAssetAnimationChannel* spareScale = FindChannel( *spareClip, mid, ANIMATIONPATH_SCALE );
        REQUIRE( GUCEF_NULL != spareScale );
        const Float32 spareValues[ 6 ] = { 1, 1, 1, 2, 1, 1 };
        ASSERT_TRUE( ValuesNear( *spareScale, spareValues, 6 ) );
        ASSERT_TRUE( GUCEF_NULL == FindClip( scene, "Lost" ) && ReportHasItem( report, REPORTITEM_SKIPPED, "Lost" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendLayeredActions( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layered actions: the slots (4.4, 5.0) and bindings (4.2) of one action give a clip per object that plays one, a slot named for an object gives its clip when nothing plays the action" )
    try
    {
        const UInt32 versions[ 3 ] = { 402, 404, 500 };
        for ( UInt32 v=0; v<3; ++v )
        {
            CAnimFile file( "layered" + CORE::UInt32ToString( versions[ v ] ), versions[ v ] );
            CTestBlendBuilder& builder = file.Builder();
            const UInt64 a = file.AddObject( "A" ), b = file.AddObject( "B" ), c = file.AddObject( "C" );

            GUCEF::vector< CTestSlot > slots;
            slots.push_back( CTestSlot( 1, "OBA" ).Curve( CTestCurve( "location", 0 ).Key( 1, 0 ).Key( 5, 4 ) ) );
            slots.push_back( CTestSlot( 2, "OBB" ).Curve( CTestCurve( "location", 1 ).Key( 1, 0 ).Key( 5, 8 ) ) );
            const UInt64 shared = AddSlottedAction( builder, "Shared", slots );
            file.Animate( a, AddAnimData( builder, shared, 1 ) );
            file.Animate( b, AddAnimData( builder, shared, 2 ) );
            (void) c;

            // nothing plays this one: the identifier of its slot names the object C
            GUCEF::vector< CTestSlot > extra;
            extra.push_back( CTestSlot( 1, "OBC" ).Curve( CTestCurve( "location", 2 ).Key( 1, 0 ).Key( 3, 6 ) ) );
            AddSlottedAction( builder, "Extra", extra );

            // and one that names nothing of the scene
            GUCEF::vector< CTestSlot > stray;
            stray.push_back( CTestSlot( 1, "OBNowhere" ).Curve( CTestCurve( "location", 2 ).Key( 1, 0 ).Key( 3, 6 ) ) );
            AddSlottedAction( builder, "Stray", stray );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( file.Import( scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( 3 == scene.animations.size() );

            const CAssetAnimation* clipA = FindClip( scene, "Shared_A" );
            const CAssetAnimation* clipB = FindClip( scene, "Shared_B" );
            const CAssetAnimation* clipC = FindClip( scene, "Extra" );
            REQUIRE( GUCEF_NULL != clipA && GUCEF_NULL != clipB && GUCEF_NULL != clipC );
            const CAssetAnimationChannel* moveA = FindChannel( *clipA, scene.FindNode( "A" ), ANIMATIONPATH_TRANSLATION );
            const CAssetAnimationChannel* moveB = FindChannel( *clipB, scene.FindNode( "B" ), ANIMATIONPATH_TRANSLATION );
            const CAssetAnimationChannel* moveC = FindChannel( *clipC, scene.FindNode( "C" ), ANIMATIONPATH_TRANSLATION );
            REQUIRE( GUCEF_NULL != moveA && GUCEF_NULL != moveB && GUCEF_NULL != moveC );
            const Float32 valuesA[ 6 ] = { 0, 0, 0, 4, 0, 0 }, valuesB[ 6 ] = { 0, 0, 0, 0, 8, 0 }, valuesC[ 6 ] = { 0, 0, 0, 0, 0, 6 }, timesA[ 2 ] = { 0.0f, 4.0f / 24.0f };
            ASSERT_TRUE( ValuesNear( *moveA, valuesA, 6 ) && ValuesNear( *moveB, valuesB, 6 ) && ValuesNear( *moveC, valuesC, 6 ) && TimesNear( *moveA, timesA, 2 ) );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "OBNowhere" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNlaStrips( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "NLA: a strip is a clip whose frames are those of the strip, a repeated strip is sampled over its length, transitions and blend modes are reported" )
    try
    {
        CAnimFile file( "nla", 300, MESHLAYOUT_POLYGON );
        CTestBlendBuilder& builder = file.Builder();
        const UInt64 strips = file.AddObject( "Strips" );

        TCurveVector walk, repeat;
        walk.push_back( CTestCurve( "location", 0 ).Key( 1, 0 ).Key( 11, 10 ) );
        repeat.push_back( CTestCurve( "location", 1 ).Key( 1, 0 ).Key( 5, 4 ) );
        const UInt64 walkAction = AddLegacyAction( builder, "Walk", walk );
        const UInt64 repeatAction = AddLegacyAction( builder, "Repeat", repeat );
        GUCEF::vector< CTestStrip > list;
        list.push_back( CTestStrip( "WalkStrip", walkAction, 10, 20, 1, 11 ) );
        list.push_back( CTestStrip( "RepeatStrip", repeatAction, 1, 9, 1, 5, 2.0f, 0, 1 ) );
        list.push_back( CTestStrip( "Fade", 0, 20, 24, 0, 0, 1.0f, 1 ) );
        file.Animate( strips, AddAnimData( builder, 0, 0, list ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( 2 == scene.animations.size() );
        const Int32 node = scene.FindNode( "Strips" );

        // the first key of the action is at the start of the strip
        const CAssetAnimation* walkClip = FindClip( scene, "WalkStrip" );
        REQUIRE( GUCEF_NULL != walkClip );
        ASSERT_TRUE( Near( walkClip->firstFrame, 10.0f ) && Near( walkClip->lastFrame, 20.0f ) && !walkClip->sampled );
        const CAssetAnimationChannel* walkMove = FindChannel( *walkClip, node, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != walkMove );
        const Float32 walkTimes[ 2 ] = { 0.0f, 10.0f / 24.0f }, walkValues[ 6 ] = { 0, 0, 0, 10, 0, 0 };
        ASSERT_TRUE( TimesNear( *walkMove, walkTimes, 2 ) && ValuesNear( *walkMove, walkValues, 6 ) );

        // the action of four frames twice: the value goes 0 1 2 3 4 1 2 3 4 over the frames 1 to 9
        const CAssetAnimation* repeatClip = FindClip( scene, "RepeatStrip" );
        REQUIRE( GUCEF_NULL != repeatClip );
        const CAssetAnimationChannel* repeatMove = FindChannel( *repeatClip, node, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != repeatMove && repeatClip->sampled && 9 == repeatMove->times.size() );
        ASSERT_TRUE( Near( repeatClip->firstFrame, 1.0f ) && Near( repeatClip->lastFrame, 9.0f ) );
        const Float32 expected[ 9 ] = { 0, 1, 2, 3, 4, 1, 2, 3, 4 };
        bool isRepeated = true;
        for ( UInt32 f=0; f<9; ++f )
            isRepeated = isRepeated && Near( repeatMove->values[ f * 3 + 1 ], expected[ f ], 1e-4f );
        ASSERT_TRUE( isRepeated );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "transitions" ) && ReportHasItem( report, REPORTITEM_APPROXIMATION, "blend mode" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformBlendAnimationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Animation" );

    TestBlendRigSkin();
    TestBlendShapeKeys();
    TestBlendModifiersOnRiggedMeshes();
    TestBlendObjectAnimation();
    TestBlendBezierAndCycles();
    TestBlendBoneAnimation();
    TestBlendLayeredActions();
    TestBlendNlaStrips();
}

/*-------------------------------------------------------------------------*/
