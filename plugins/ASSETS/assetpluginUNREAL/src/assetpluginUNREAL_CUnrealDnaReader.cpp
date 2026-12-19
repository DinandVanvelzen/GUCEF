/*
 *  assetpluginUNREAL: reads the MetaHuman DNA binary (the layers of a facial or body rig)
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

#include <string.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H
#include "assetpluginUNREAL_CUnrealDnaReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H ? */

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

namespace {

/** A big endian cursor over the bytes of a section; the first failure is kept, every read after it returns 0 */
class CCursor
{
    public:

    CCursor( const UInt8* data, UInt32 size ) : m_data( data ), m_size( size ), m_pos( 0 ), m_ok( true ), m_what() {}

    bool IsOk( void ) const { return m_ok; }
    UInt32 GetPosition( void ) const { return m_pos; }
    UInt32 GetRemaining( void ) const { return m_size - m_pos; }
    bool IsAtEnd( void ) const { return m_ok && m_pos == m_size; }

    void Fail( const CORE::CString& what ) { if ( m_ok ) { m_ok = false; m_what = what + " at byte " + CORE::UInt32ToString( m_pos ); } }
    const CORE::CString& GetFailure( void ) const { return m_what; }

    UInt8 U8( void )
    {
        if ( !Take( 1 ) )
            return 0;
        return m_data[ m_pos - 1 ];
    }

    UInt16 U16( void )
    {
        if ( !Take( 2 ) )
            return 0;
        return (UInt16) ( ( m_data[ m_pos - 2 ] << 8 ) | m_data[ m_pos - 1 ] );
    }

    UInt32 U32( void )
    {
        if ( !Take( 4 ) )
            return 0;
        return ( (UInt32) m_data[ m_pos - 4 ] << 24 ) | ( (UInt32) m_data[ m_pos - 3 ] << 16 ) | ( (UInt32) m_data[ m_pos - 2 ] << 8 ) | (UInt32) m_data[ m_pos - 1 ];
    }

    Float32 F32( void )
    {
        const UInt32 bits = U32();
        Float32 value;
        memcpy( &value, &bits, 4 );
        return m_ok ? value : 0.0f;
    }

    /** A count of items of 'itemSize' bytes that must fit in what is left */
    UInt32 Count( UInt32 itemSize )
    {
        const UInt32 n = U32();
        if ( m_ok && (UInt64) n * itemSize > GetRemaining() )
            Fail( "a count of " + CORE::UInt32ToString( n ) + " items is larger than the rest of the section" );
        return m_ok ? n : 0;
    }

    CORE::CString String( void )
    {
        const UInt32 n = Count( 1 );
        if ( !m_ok || !Take( n ) )
            return CORE::CString::Empty;
        return CORE::CString( reinterpret_cast< const char* >( m_data + m_pos - n ), n );
    }

    void U16s( GUCEF::vector< UInt16 >& out )
    {
        const UInt32 n = Count( 2 );
        out.resize( n );
        for ( UInt32 i=0; i<n && m_ok; ++i )
            out[ i ] = U16();
    }

    void U32s( GUCEF::vector< UInt32 >& out )
    {
        const UInt32 n = Count( 4 );
        out.resize( n );
        for ( UInt32 i=0; i<n && m_ok; ++i )
            out[ i ] = U32();
    }

    void F32s( GUCEF::vector< Float32 >& out )
    {
        const UInt32 n = Count( 4 );
        out.resize( n );
        for ( UInt32 i=0; i<n && m_ok; ++i )
            out[ i ] = F32();
    }

    void Strings( CORE::CString::StringVector& out )
    {
        const UInt32 n = Count( 4 );
        out.clear();
        for ( UInt32 i=0; i<n && m_ok; ++i )
            out.push_back( String() );
    }

    private:

    bool Take( UInt32 n )
    {
        if ( !m_ok )
            return false;
        if ( n > m_size - m_pos )
        {
            Fail( "the section ends before " + CORE::UInt32ToString( n ) + " more bytes" );
            return false;
        }
        m_pos += n;
        return true;
    }

    const UInt8* m_data;
    UInt32 m_size;
    UInt32 m_pos;
    bool m_ok;
    CORE::CString m_what;
};

/** A conditional table: input and output indices, then from, to, slope and cut */
void
ReadConditionalTable( CCursor& c, ASSETCONVERTER::CAssetRigLogic::SConditionalTable& table )
{GUCEF_TRACE;

    c.U16s( table.inputs );
    c.U16s( table.outputs );
    c.F32s( table.from );
    c.F32s( table.to );
    c.F32s( table.slope );
    c.F32s( table.cut );
}

/** A LOD mapping: the lods vector, then a vector of indices per LOD */
void
ReadLodMapping( CCursor& c, CUnrealDnaReader::SLodMapping& mapping )
{GUCEF_TRACE;

    c.U16s( mapping.lods );
    const UInt32 n = c.Count( 4 );
    mapping.indices.assign( n, CUnrealDnaReader::TUInt16Vector() );
    for ( UInt32 i=0; i<n && c.IsOk(); ++i )
        c.U16s( mapping.indices[ i ] );
}

/** The failure of a section as the reason that the reader reports */
CORE::CString
SectionFailure( const char* id, const CCursor& c )
{GUCEF_TRACE;

    if ( !c.IsOk() )
        return CORE::CString( "The DNA layer '" ) + id + "' is damaged: " + c.GetFailure();
    return CORE::CString( "The DNA layer '" ) + id + "' does not end where its section ends: " + CORE::UInt32ToString( c.GetRemaining() ) + " bytes are left over";
}

}

/*-------------------------------------------------------------------------*/

CUnrealDnaReader::SSection::SSection( void ) : id(), versionA( 0 ), versionB( 0 ), offset( 0 ), size( 0 ), bytes(), decoded( false ), empty( false ) {GUCEF_TRACE;}

CUnrealDnaReader::SDescriptor::SDescriptor( void )
    : name(), archetype( 0 ), gender( 0 ), age( 0 ), metadata(), translationUnit( 0 ), rotationUnit( 0 ), lodCount( 0 ), maxLod( 0 ), complexity(), databaseName()
{GUCEF_TRACE;

    coordinateSystem[ 0 ] = coordinateSystem[ 1 ] = coordinateSystem[ 2 ] = 0;
}

CUnrealDnaReader::SBehavior::SBehavior( void )
    : guiToRaw(), psdCount( 0 ), psdRows(), psdColumns(), psdValues(), jointRows( 0 ), jointColumns( 0 ), jointGroups(), blendShapeLods(), blendShapeInputs(), blendShapeOutputs(), animatedMapLods(), rawToAnimatedMaps()
{GUCEF_TRACE;

}

UInt32 CUnrealDnaReader::SMesh::GetPositionCount( void ) const { return (UInt32) positions[ 0 ].size(); }
UInt32 CUnrealDnaReader::SMesh::GetFaceCount( void ) const { return faceStarts.empty() ? 0 : (UInt32) faceStarts.size() - 1; }

/*-------------------------------------------------------------------------*/

CUnrealDnaReader::CUnrealDnaReader( void )
    : m_generation( 0 ), m_version( 0 ), m_sections(), m_hasDefinition( false ), m_hasBehavior( false ), m_hasGeometry( false ), m_descriptor(), m_definition(), m_behavior(), m_meshes(), m_rbf(), m_hasRbfSolvers( false ), m_hasRbfPoses( false ), m_mlControlNames(), m_ml(), m_jointRepresentations(), m_hasJointRepresentations( false ), m_twists(), m_swings(), m_hasTwistSwing( false ), m_hasDescriptorExt( false ), m_rotationSequence( 0 ), m_faceWindingOrder( -1 )
{GUCEF_TRACE;
    m_rotationSigns[ 0 ] = m_rotationSigns[ 1 ] = m_rotationSigns[ 2 ] = 1.0f;

}

/*-------------------------------------------------------------------------*/

void
CUnrealDnaReader::Clear( void )
{GUCEF_TRACE;

    m_generation = 0;
    m_version = 0;
    m_sections.clear();
    m_hasDefinition = m_hasBehavior = m_hasGeometry = false;
    m_descriptor = SDescriptor();
    m_definition = SDefinition();
    m_behavior = SBehavior();
    m_meshes.clear();
    m_rbf = SRbf();
    m_rbfPoseIo.clear();
    m_hasRbfSolvers = m_hasRbfPoses = m_hasJointRepresentations = false;
    m_mlControlNames.clear();
    m_ml = SMachineLearning();
    m_jointRepresentations = SJointRepresentations();
    m_twists.clear();
    m_swings.clear();
    m_hasTwistSwing = m_hasDescriptorExt = false;
    m_rotationSequence = 0;
    m_faceWindingOrder = -1;
    m_rotationSigns[ 0 ] = m_rotationSigns[ 1 ] = m_rotationSigns[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::IsDna( const void* bytes, UInt64 size )
{GUCEF_TRACE;

    return size >= 3 && 0 == memcmp( bytes, "DNA", 3 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::Read( const void* bytes, UInt64 size, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    if ( !IsDna( bytes, size ) )
    {
        error = "The data is not a DNA: it does not start with the signature DNA";
        return false;
    }
    if ( size > 0xFFFFFFFFull )
    {
        error = "The DNA is larger than 4 GiB";
        return false;
    }
    const UInt8* data = static_cast< const UInt8* >( bytes );
    CCursor header( data + 3, (UInt32) size - 3 );
    m_generation = header.U16();
    m_version = header.U16();
    const UInt32 sectionCount = header.U32();
    if ( !header.IsOk() )
    {
        error = "The DNA header is damaged: " + header.GetFailure();
        return false;
    }
    if ( KnownGeneration != m_generation || ( 5 != m_version && 8 != m_version ) )
    {
        error = "The DNA is of generation " + CORE::UInt32ToString( m_generation ) + " version " + CORE::UInt32ToString( m_version ) + ", which this reader does not know: it reads DNA 2.5 and 2.8";
        Clear();
        return false;
    }
    if ( sectionCount > 64 )
    {
        error = "The DNA states " + CORE::UInt32ToString( sectionCount ) + " sections";
        Clear();
        return false;
    }
    // the table follows the header: per section four id bytes, two version words, the offset and the size
    CCursor table( data + 3 + 8, (UInt32) size - 3 - 8 );
    for ( UInt32 s=0; s<sectionCount; ++s )
    {
        SSection section;
        if ( table.GetRemaining() < 16 )
        {
            error = "The section table of the DNA is damaged: it ends before section " + CORE::UInt32ToString( s );
            Clear();
            return false;
        }
        const UInt32 pos = table.GetPosition();
        section.id = CORE::CString( reinterpret_cast< const char* >( data + 3 + 8 + pos ), 4 );
        table.U32();
        section.versionA = table.U16();
        section.versionB = table.U16();
        section.offset = table.U32();
        section.size = table.U32();
        if ( (UInt64) section.offset + section.size > size )
        {
            error = "The DNA section '" + section.id + "' (offset " + CORE::UInt32ToString( section.offset ) + ", " + CORE::UInt32ToString( section.size ) + " bytes) lies beyond the end of the data";
            Clear();
            return false;
        }
        m_sections.push_back( section );
    }

    for ( size_t s=0; s<m_sections.size(); ++s )
    {
        SSection& section = m_sections[ s ];
        const UInt8* at = data + section.offset;
        bool ok = true;
        if ( "desc" == section.id )
            ok = ReadDescriptor( at, section.size, error ), section.decoded = ok;
        else if ( "defn" == section.id )
            ok = ReadDefinition( at, section.size, error ), section.decoded = ok, m_hasDefinition = ok;
        else if ( "bhvr" == section.id )
            ok = ReadBehavior( at, section.size, error ), section.decoded = ok, m_hasBehavior = ok;
        else if ( "geom" == section.id )
            ok = ReadGeometry( at, section.size, error ), section.decoded = ok, m_hasGeometry = ok;
        else if ( "rbfb" == section.id )
            ok = ReadRbfSolvers( at, section.size, error ), section.decoded = ok, m_hasRbfSolvers = ok;
        else if ( "rbfe" == section.id )
            ok = ReadRbfPoses( at, section.size, error ), section.decoded = ok, m_hasRbfPoses = ok;
        else if ( "jbmd" == section.id )
            ok = ReadJointRepresentations( at, section.size, error ), section.decoded = ok, m_hasJointRepresentations = ok;
        else if ( "twsw" == section.id )
            ok = ReadTwistSwing( at, section.size, error ), section.decoded = ok, m_hasTwistSwing = ok;
        else if ( "dsce" == section.id )
            ok = ReadDescriptorExt( at, section.size, error ), section.decoded = ok, m_hasDescriptorExt = ok;
        else if ( "mlbh" == section.id )
            ok = ReadMachineLearning( at, section.size, error ), section.decoded = ok;
        else if ( "mlbe" == section.id )
            ok = ReadMachineLearningExt( at, section.size, error ), section.decoded = ok;
        if ( !section.decoded )
        {
            section.bytes.assign( at, at + section.size );
            section.empty = true;
            for ( UInt32 b=0; b<section.size && section.empty; ++b )
                section.empty = 0 == at[ b ];
        }
        if ( !ok )
        {
            Clear();
            return false;
        }
    }
    if ( m_hasRbfSolvers != m_hasRbfPoses )
    {
        error = CORE::CString( "The DNA has the RBF layer '" ) + ( m_hasRbfSolvers ? "rbfb" : "rbfe" ) + "' without the layer '" + ( m_hasRbfSolvers ? "rbfe" : "rbfb" ) + "'";
        Clear();
        return false;
    }
    if ( m_hasRbfSolvers )
    {
        if ( m_rbf.poses.size() != m_rbfPoseIo.size() )
        {
            error = "The DNA layers 'rbfb' and 'rbfe' are inconsistent: " + CORE::UInt64ToString( m_rbf.poses.size() ) + " poses with a name and a scale, " + CORE::UInt64ToString( m_rbfPoseIo.size() ) + " poses with controls";
            Clear();
            return false;
        }
        for ( size_t p=0; p<m_rbf.poses.size(); ++p )
        {
            m_rbf.poses[ p ].inputControls = m_rbfPoseIo[ p ].inputControls;
            m_rbf.poses[ p ].outputControls = m_rbfPoseIo[ p ].outputControls;
            m_rbf.poses[ p ].outputWeights = m_rbfPoseIo[ p ].outputWeights;
        }
        m_rbfPoseIo.clear();
    }
    if ( GUCEF_NULL == FindSection( "desc" ) )
    {
        error = "The DNA has no descriptor layer (desc)";
        Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadDescriptor( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    // the complexity is a string; a rig written with a number there is read as one, whichever of the two ends the layer exactly
    for ( UInt32 attempt=0; attempt<2; ++attempt )
    {
        CCursor c( data, size );
        SDescriptor d;
        d.name = c.String();
        d.archetype = c.U16();
        d.gender = c.U16();
        d.age = c.U16();
        const UInt32 metadata = c.Count( 8 );
        for ( UInt32 i=0; i<metadata && c.IsOk(); ++i )
        {
            const CORE::CString key = c.String();
            d.metadata.push_back( std::pair< CORE::CString, CORE::CString >( key, c.String() ) );
        }
        d.translationUnit = c.U16();
        d.rotationUnit = c.U16();
        for ( UInt32 a=0; a<3; ++a )
            d.coordinateSystem[ a ] = c.U16();
        d.lodCount = c.U16();
        d.maxLod = c.U16();
        if ( 0 == attempt )
            d.complexity = c.String();
        else
            d.complexity = CORE::UInt32ToString( c.U16() );
        d.databaseName = c.String();
        if ( c.IsAtEnd() )
        {
            m_descriptor = d;
            return true;
        }
        if ( 1 == attempt )
        {
            error = SectionFailure( "desc", c );
            return false;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadDefinition( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    SDefinition& d = m_definition;
    d = SDefinition();
    ReadLodMapping( c, d.jointLods );
    ReadLodMapping( c, d.blendShapeLods );
    ReadLodMapping( c, d.animatedMapLods );
    ReadLodMapping( c, d.meshLods );
    c.Strings( d.guiControls );
    c.Strings( d.rawControls );
    c.Strings( d.joints );
    c.Strings( d.blendShapes );
    c.Strings( d.animatedMaps );
    c.Strings( d.meshes );
    c.U16s( d.meshOfChannel );
    c.U16s( d.channelOfMesh );
    c.U16s( d.jointHierarchy );
    for ( UInt32 a=0; a<3; ++a )
        c.F32s( d.neutralTranslations[ a ] );
    for ( UInt32 a=0; a<3; ++a )
        c.F32s( d.neutralRotations[ a ] );
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "defn", c );
        return false;
    }
    const size_t joints = d.joints.size();
    if ( d.jointHierarchy.size() != joints || d.meshOfChannel.size() != d.channelOfMesh.size() )
    {
        error = "The DNA layer 'defn' is inconsistent: " + CORE::UInt64ToString( joints ) + " joints with " + CORE::UInt64ToString( d.jointHierarchy.size() ) + " hierarchy entries";
        return false;
    }
    for ( UInt32 a=0; a<3; ++a )
        if ( d.neutralTranslations[ a ].size() != joints || d.neutralRotations[ a ].size() != joints )
        {
            error = "The DNA layer 'defn' is inconsistent: the neutral pose does not have one entry per joint";
            return false;
        }
    for ( size_t j=0; j<joints; ++j )
        if ( d.jointHierarchy[ j ] >= joints )
        {
            error = "The DNA layer 'defn' is inconsistent: joint " + CORE::UInt64ToString( j ) + " has the parent " + CORE::UInt32ToString( d.jointHierarchy[ j ] );
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadBehavior( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    SBehavior& b = m_behavior;
    b = SBehavior();
    b.psdCount = c.U16();
    ReadConditionalTable( c, b.guiToRaw );
    c.U16s( b.psdRows );
    c.U16s( b.psdColumns );
    c.F32s( b.psdValues );
    b.jointRows = c.U16();
    b.jointColumns = c.U16();
    const UInt32 groups = c.Count( 4 );
    b.jointGroups.assign( groups, ASSETCONVERTER::CAssetRigLogic::SJointGroup() );
    for ( UInt32 g=0; g<groups && c.IsOk(); ++g )
    {
        ASSETCONVERTER::CAssetRigLogic::SJointGroup& group = b.jointGroups[ g ];
        c.U16s( group.lods );
        c.U16s( group.inputs );
        c.U16s( group.outputs );
        c.F32s( group.values );
        c.U16s( group.joints );
    }
    c.U16s( b.blendShapeLods );
    c.U16s( b.blendShapeInputs );
    c.U16s( b.blendShapeOutputs );
    c.U16s( b.animatedMapLods );
    ReadConditionalTable( c, b.rawToAnimatedMaps );
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "bhvr", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadRbfSolvers( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    SRbf& rbf = m_rbf;
    rbf.solverLods = SLodMapping();
    rbf.solvers.clear();
    rbf.poses.clear();
    ReadLodMapping( c, rbf.solverLods );
    const UInt32 solverCount = c.Count( 4 );
    rbf.solvers.assign( solverCount, ASSETCONVERTER::CAssetRigLogic::SRbfSolver() );
    for ( UInt32 s=0; s<solverCount && c.IsOk(); ++s )
    {
        ASSETCONVERTER::CAssetRigLogic::SRbfSolver& solver = rbf.solvers[ s ];
        const UInt32 byteSize = c.U32();
        const UInt32 start = c.GetPosition();
        solver.name = c.String();
        c.U16s( solver.rawControls );
        c.U16s( solver.poses );
        c.F32s( solver.targetValues );
        solver.radius = c.F32();
        solver.weightThreshold = c.F32();
        solver.solverType = c.U16();
        solver.automaticRadius = 0 == c.U16();
        solver.distanceMethod = c.U16();
        solver.normalizeMethod = c.U16();
        solver.functionType = c.U16();
        solver.twistAxis = c.U16();
        if ( c.IsOk() && c.GetPosition() - start != byteSize )
            c.Fail( "the RBF solver " + CORE::UInt32ToString( s ) + " is " + CORE::UInt32ToString( c.GetPosition() - start ) + " bytes where it states " + CORE::UInt32ToString( byteSize ) );
    }
    const UInt32 poseCount = c.Count( 8 );
    rbf.poses.assign( poseCount, ASSETCONVERTER::CAssetRigLogic::SRbfPose() );
    for ( UInt32 p=0; p<poseCount && c.IsOk(); ++p )
    {
        rbf.poses[ p ].name = c.String();
        rbf.poses[ p ].scale = c.F32();
    }
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "rbfb", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadRbfPoses( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    c.Strings( m_rbf.poseControlNames );
    const UInt32 poseCount = c.Count( 12 );
    m_rbfPoseIo.assign( poseCount, SPoseIo() );
    for ( UInt32 p=0; p<poseCount && c.IsOk(); ++p )
    {
        c.U16s( m_rbfPoseIo[ p ].inputControls );
        c.U16s( m_rbfPoseIo[ p ].outputControls );
        c.F32s( m_rbfPoseIo[ p ].outputWeights );
    }
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "rbfe", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadMachineLearning( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    // RawMachineLearnedBehavior: the control names, the LOD mapping of the networks, the mesh regions (per mesh the region names,
    // then per mesh per region the networks), then the networks (RawNeuralNetwork: a byte size of what follows, the output and the
    // input indices, the layers: biases, weights, then the activation function id and its parameters)
    CCursor c( data, size );
    SMachineLearning& ml = m_ml;
    ml.networkLods = SLodMapping();
    ml.regionNames.clear();
    ml.regionNetworks.clear();
    ml.networks.clear();
    c.Strings( m_mlControlNames );
    ReadLodMapping( c, ml.networkLods );
    const UInt32 meshCount = c.Count( 4 );
    ml.regionNames.assign( meshCount, CORE::CString::StringVector() );
    for ( UInt32 m=0; m<meshCount && c.IsOk(); ++m )
        c.Strings( ml.regionNames[ m ] );
    const UInt32 indexMeshCount = c.Count( 4 );
    ml.regionNetworks.assign( indexMeshCount, GUCEF::vector< TUInt16Vector >() );
    for ( UInt32 m=0; m<indexMeshCount && c.IsOk(); ++m )
    {
        const UInt32 regionCount = c.Count( 4 );
        ml.regionNetworks[ m ].assign( regionCount, TUInt16Vector() );
        for ( UInt32 r=0; r<regionCount && c.IsOk(); ++r )
            c.U16s( ml.regionNetworks[ m ][ r ] );
    }
    const UInt32 networkCount = c.Count( 4 );
    ml.networks.assign( networkCount, SMlNetwork() );
    for ( UInt32 n=0; n<networkCount && c.IsOk(); ++n )
    {
        SMlNetwork& network = ml.networks[ n ];
        const UInt32 byteSize = c.U32();
        const UInt32 start = c.GetPosition();
        c.U16s( network.outputIndices );
        c.U16s( network.inputIndices );
        const UInt32 layerCount = c.Count( 4 );
        network.layers.assign( layerCount, ANIMATION::CRigLogicDefinition::SMlLayer() );
        for ( UInt32 l=0; l<layerCount && c.IsOk(); ++l )
        {
            ANIMATION::CRigLogicDefinition::SMlLayer& layer = network.layers[ l ];
            c.F32s( layer.biases );
            c.F32s( layer.weights );
            layer.activation = c.U16();
            c.F32s( layer.activationParameters );
        }
        if ( c.IsOk() && c.GetPosition() - start != byteSize )
            c.Fail( "neural network " + CORE::UInt32ToString( n ) + " states " + CORE::UInt32ToString( byteSize ) + " bytes and spans " + CORE::UInt32ToString( c.GetPosition() - start ) );
    }
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "mlbh", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadMachineLearningExt( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    // RawMachineLearnedBehaviorExt: per type the LOD mappings of its operation sets, then per set the operations (RawMLOperation: the
    // parameters, the dependency set and operation indices, the operation type); then the joints (parameter keys and values, input
    // and output indices)
    CCursor c( data, size );
    SMachineLearning& ml = m_ml;
    ml.types.clear();
    const UInt32 typeCount = c.Count( 4 );
    ml.types.assign( typeCount, SMlType() );
    for ( UInt32 t=0; t<typeCount && c.IsOk(); ++t )
    {
        SMlType& type = ml.types[ t ];
        const UInt32 lodCount = c.Count( 4 );
        type.setLods.assign( lodCount, SLodMapping() );
        for ( UInt32 l=0; l<lodCount && c.IsOk(); ++l )
            ReadLodMapping( c, type.setLods[ l ] );
        const UInt32 setCount = c.Count( 4 );
        type.sets.assign( setCount, ANIMATION::CRigLogicDefinition::SMlOperation::TVector() );
        for ( UInt32 s=0; s<setCount && c.IsOk(); ++s )
        {
            const UInt32 operationCount = c.Count( 4 );
            type.sets[ s ].assign( operationCount, ANIMATION::CRigLogicDefinition::SMlOperation() );
            for ( UInt32 o=0; o<operationCount && c.IsOk(); ++o )
            {
                ANIMATION::CRigLogicDefinition::SMlOperation& operation = type.sets[ s ][ o ];
                c.U32s( operation.parameters );
                c.U16s( operation.dependencySets );
                c.U16s( operation.dependencyOperations );
                operation.type = c.U16();
            }
        }
    }
    c.U16s( ml.jointParameterKeys );
    c.U16s( ml.jointParameterValues );
    c.U16s( ml.jointInputs );
    c.U16s( ml.jointOutputs );
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "mlbe", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadJointRepresentations( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    const UInt32 joints = c.Count( 6 );
    SJointRepresentations& r = m_jointRepresentations;
    r = SJointRepresentations();
    r.translation.resize( joints );
    r.rotation.resize( joints );
    r.scale.resize( joints );
    for ( UInt32 j=0; j<joints && c.IsOk(); ++j )
    {
        r.translation[ j ] = c.U16();
        r.rotation[ j ] = c.U16();
        r.scale[ j ] = c.U16();
    }
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "jbmd", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadTwistSwing( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    m_twists.clear();
    m_swings.clear();
    for ( int pass=0; pass<2; ++pass )
    {
        TTwistSwingVector& setups = 0 == pass ? m_twists : m_swings;
        const UInt32 count = c.Count( 14 );
        setups.assign( count, STwistSwing() );
        for ( UInt32 s=0; s<count && c.IsOk(); ++s )
        {
            c.F32s( setups[ s ].blendWeights );
            c.U16s( setups[ s ].outputJoints );
            c.U16s( setups[ s ].inputControls );
            setups[ s ].twistAxis = c.U16();
        }
    }
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "twsw", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadDescriptorExt( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    // the rotation sequence and the three signs are 32 bit values; a face winding order byte follows in the newer versions
    CCursor c( data, size );
    m_rotationSequence = c.U32();
    for ( int a=0; a<3; ++a )
    {
        const Int32 sign = (Int32) c.U32();
        m_rotationSigns[ a ] = sign < 0 ? -1.0f : 1.0f;
        if ( c.IsOk() && sign != 1 && sign != -1 )
            c.Fail( "a rotation sign of dsce is neither 1 nor -1" );
    }
    m_faceWindingOrder = -1;
    if ( c.IsOk() && c.GetRemaining() == 1 )
        m_faceWindingOrder = (Int32) c.U8();
    if ( !c.IsAtEnd() || m_rotationSequence > 5 )
    {
        error = SectionFailure( "dsce", c );
        if ( c.IsOk() )
            error = "The DNA layer 'dsce' names a rotation sequence beyond the six of the format";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaReader::ReadGeometry( const UInt8* data, UInt32 size, CORE::CString& error )
{GUCEF_TRACE;

    CCursor c( data, size );
    const UInt32 meshCount = c.Count( 4 );
    m_meshes.assign( meshCount, SMesh() );
    for ( UInt32 m=0; m<meshCount && c.IsOk(); ++m )
    {
        SMesh& mesh = m_meshes[ m ];
        mesh.sizeMarker = c.U32();
        for ( UInt32 a=0; a<3; ++a )
            c.F32s( mesh.positions[ a ] );
        for ( UInt32 a=0; a<2; ++a )
            c.F32s( mesh.texCoords[ a ] );
        for ( UInt32 a=0; a<3; ++a )
            c.F32s( mesh.normals[ a ] );
        c.U32s( mesh.layoutPositions );
        c.U32s( mesh.layoutTexCoords );
        c.U32s( mesh.layoutNormals );
        const UInt32 faces = c.Count( 4 );
        mesh.faceStarts.reserve( faces + 1 );
        mesh.faceStarts.push_back( 0 );
        for ( UInt32 f=0; f<faces && c.IsOk(); ++f )
        {
            const UInt32 corners = c.Count( 4 );
            for ( UInt32 k=0; k<corners && c.IsOk(); ++k )
                mesh.faceCorners.push_back( c.U32() );
            mesh.faceStarts.push_back( (UInt32) mesh.faceCorners.size() );
        }
        mesh.maxInfluences = c.U16();
        const UInt32 skinned = c.Count( 8 );
        mesh.skinStarts.reserve( skinned + 1 );
        mesh.skinStarts.push_back( 0 );
        for ( UInt32 v=0; v<skinned && c.IsOk(); ++v )
        {
            GUCEF::vector< Float32 > weights;
            GUCEF::vector< UInt16 > joints;
            c.F32s( weights );
            c.U16s( joints );
            if ( c.IsOk() && weights.size() != joints.size() )
                c.Fail( "a vertex has " + CORE::UInt64ToString( weights.size() ) + " skin weights for " + CORE::UInt64ToString( joints.size() ) + " joints" );
            mesh.skinWeights.insert( mesh.skinWeights.end(), weights.begin(), weights.end() );
            mesh.skinJoints.insert( mesh.skinJoints.end(), joints.begin(), joints.end() );
            mesh.skinStarts.push_back( (UInt32) mesh.skinWeights.size() );
        }
        const UInt32 targets = c.Count( 4 );
        mesh.targets.assign( targets, SBlendShapeTarget() );
        for ( UInt32 t=0; t<targets && c.IsOk(); ++t )
        {
            SBlendShapeTarget& target = mesh.targets[ t ];
            for ( UInt32 a=0; a<3; ++a )
                c.F32s( target.deltas[ a ] );
            c.U32s( target.vertices );
            target.channel = c.U16();
            if ( c.IsOk() && ( target.deltas[ 0 ].size() != target.vertices.size() || target.deltas[ 1 ].size() != target.vertices.size() || target.deltas[ 2 ].size() != target.vertices.size() ) )
                c.Fail( "a blend shape target has deltas that do not match its vertices" );
        }
        if ( c.IsOk() && ( mesh.positions[ 1 ].size() != mesh.positions[ 0 ].size() || mesh.positions[ 2 ].size() != mesh.positions[ 0 ].size() ||
                           mesh.layoutTexCoords.size() != mesh.layoutPositions.size() || mesh.layoutNormals.size() != mesh.layoutPositions.size() ) )
            c.Fail( "the mesh " + CORE::UInt32ToString( m ) + " has position, texture coordinate or normal data of different sizes" );
    }
    if ( !c.IsAtEnd() )
    {
        error = SectionFailure( "geom", c );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16 CUnrealDnaReader::GetGeneration( void ) const { return m_generation; }
UInt16 CUnrealDnaReader::GetVersion( void ) const { return m_version; }
const CUnrealDnaReader::TSectionVector& CUnrealDnaReader::GetSections( void ) const { return m_sections; }
bool CUnrealDnaReader::HasDefinition( void ) const { return m_hasDefinition; }
bool CUnrealDnaReader::HasBehavior( void ) const { return m_hasBehavior; }
bool CUnrealDnaReader::HasGeometry( void ) const { return m_hasGeometry; }
const CUnrealDnaReader::SDescriptor& CUnrealDnaReader::GetDescriptor( void ) const { return m_descriptor; }
const CUnrealDnaReader::SDefinition& CUnrealDnaReader::GetDefinition( void ) const { return m_definition; }
const CUnrealDnaReader::SBehavior& CUnrealDnaReader::GetBehavior( void ) const { return m_behavior; }
const CUnrealDnaReader::TMeshVector& CUnrealDnaReader::GetMeshes( void ) const { return m_meshes; }
bool CUnrealDnaReader::HasRbf( void ) const { return m_hasRbfSolvers && m_hasRbfPoses; }
const CUnrealDnaReader::SRbf& CUnrealDnaReader::GetRbf( void ) const { return m_rbf; }
const CORE::CString::StringVector& CUnrealDnaReader::GetSolverPoseNames( void ) const { return m_rbf.poseControlNames; }
const CORE::CString::StringVector& CUnrealDnaReader::GetMlControlNames( void ) const { return m_mlControlNames; }
const CUnrealDnaReader::SMachineLearning& CUnrealDnaReader::GetMachineLearning( void ) const { return m_ml; }
bool CUnrealDnaReader::HasJointRepresentations( void ) const { return m_hasJointRepresentations; }
bool CUnrealDnaReader::HasTwistSwing( void ) const { return m_hasTwistSwing; }
const CUnrealDnaReader::TTwistSwingVector& CUnrealDnaReader::GetTwists( void ) const { return m_twists; }
const CUnrealDnaReader::TTwistSwingVector& CUnrealDnaReader::GetSwings( void ) const { return m_swings; }
bool CUnrealDnaReader::HasDescriptorExt( void ) const { return m_hasDescriptorExt; }
UInt32 CUnrealDnaReader::GetRotationSequence( void ) const { return m_rotationSequence; }
const Float32* CUnrealDnaReader::GetRotationSigns( void ) const { return m_rotationSigns; }
Int32 CUnrealDnaReader::GetFaceWindingOrder( void ) const { return m_faceWindingOrder; }
const CUnrealDnaReader::SJointRepresentations& CUnrealDnaReader::GetJointRepresentations( void ) const { return m_jointRepresentations; }

/*-------------------------------------------------------------------------*/

const CUnrealDnaReader::SSection*
CUnrealDnaReader::FindSection( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sections.size(); ++s )
        if ( m_sections[ s ].id == id )
            return &m_sections[ s ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealDnaReader::GetUndecodedSectionIds( void ) const
{GUCEF_TRACE;

    CORE::CString ids;
    for ( size_t s=0; s<m_sections.size(); ++s )
        if ( !m_sections[ s ].decoded && !m_sections[ s ].empty )
            ids += ( ids.IsNULLOrEmpty() ? "" : ", " ) + m_sections[ s ].id;
    return ids;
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
