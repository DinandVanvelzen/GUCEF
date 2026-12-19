/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CCHUNKLISTIO_H
#include "gucefANIMATION_CChunkListIo.h"
#define GUCEF_ANIMATION_CCHUNKLISTIO_H
#endif /* GUCEF_ANIMATION_CCHUNKLISTIO_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#include "gucefANIMATION_CAnimationChunkReader.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKREADER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#include "gucefANIMATION_CAnimationChunkWriter.h"
#define GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H
#endif /* GUCEF_ANIMATION_CANIMATIONCHUNKWRITER_H ? */

#include "gucefANIMATION_CRigLogicDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CRigLogicDefinition::Magic = "GUPRIGLG";
const char* const CRigLogicDefinition::FileExtension = "guprig";
const UInt32 CRigLogicDefinition::OutputsPerJoint;
const UInt32 CRigLogicDefinition::InvalidIndex;
const UInt16 CRigLogicDefinition::VersionMajor;
const UInt16 CRigLogicDefinition::VersionMinor;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CRigLogicDefinition::SConditionalTable TTable;

/*-------------------------------------------------------------------------*/

void
WriteTable( CORE::CBinaryWireWriter& writer, const TTable& table )
{GUCEF_TRACE;
    CChunkListIo::WriteUInt16s( writer, table.inputs );
    CChunkListIo::WriteUInt16s( writer, table.outputs );
    CChunkListIo::CChunkListIo::WriteFloats( writer, table.from );
    CChunkListIo::CChunkListIo::WriteFloats( writer, table.to );
    CChunkListIo::CChunkListIo::WriteFloats( writer, table.slope );
    CChunkListIo::CChunkListIo::WriteFloats( writer, table.cut );
}

/*-------------------------------------------------------------------------*/

bool
ReadTable( CORE::CBinaryWireReader& reader, TTable& table )
{GUCEF_TRACE;
    return CChunkListIo::ReadUInt16s( reader, table.inputs ) && CChunkListIo::ReadUInt16s( reader, table.outputs ) &&
           CChunkListIo::CChunkListIo::ReadFloats( reader, table.from ) && CChunkListIo::CChunkListIo::ReadFloats( reader, table.to ) &&
           CChunkListIo::CChunkListIo::ReadFloats( reader, table.slope ) && CChunkListIo::CChunkListIo::ReadFloats( reader, table.cut );
}

/*-------------------------------------------------------------------------*/

/** Whether every value of the list is below the limit */
bool
AllBelow( const CRigLogicDefinition::TUInt16Vector& values, size_t limit )
{GUCEF_TRACE;
    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ] >= limit )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const char* why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The four character codes of the chunks of the file form */
const char* const ChunkHead = "HEAD";
const char* const ChunkNames = "NAME";
const char* const ChunkNeutral = "NEUT";
const char* const ChunkConditional = "COND";
const char* const ChunkPsd = "PSDS";
const char* const ChunkJoints = "JNTS";
const char* const ChunkBlendShapes = "BSHP";

/*-------------------------------------------------------------------------*/

void
AddChunk( CAnimationChunkWriter& file, const char* fourCC, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;
    file.AddChunk( CAnimationChunkWriter::MakeFourCC( fourCC ), CAnimationChunkWriter::CHUNKFLAG_REQUIRED, data.GetConstBufferPtr(), data.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

const CAnimationChunkReader::SChunk*
FindChunk( const CAnimationChunkReader& file, const char* fourCC, CORE::CString& problem )
{GUCEF_TRACE;
    const CAnimationChunkReader::SChunk* chunk = file.FindChunk( CAnimationChunkWriter::MakeFourCC( fourCC ) );
    if ( GUCEF_NULL == chunk )
        problem = CORE::CString( "missing chunk " ) + fourCC;
    return chunk;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicDefinition::SConditionalTable::SConditionalTable( void )
    : inputs()
    , outputs()
    , from()
    , to()
    , slope()
    , cut()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::SConditionalTable::HasConsistentSizes( void ) const
{GUCEF_TRACE;
    return outputs.size() == inputs.size() && from.size() == inputs.size() && to.size() == inputs.size() &&
           slope.size() == inputs.size() && cut.size() == inputs.size();
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SJointGroup::SJointGroup( void )
    : lods()
    , inputs()
    , outputs()
    , values()
    , joints()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SContent::SContent( void )
    : name()
    , lodCount( 1 )
    , clampRawControls( true )
    , guiControls()
    , rawControls()
    , blendShapes()
    , animatedMaps()
    , jointNames()
    , neutralTranslations()
    , neutralRotations()
    , neutralRotationsAreQuaternions( false )
    , rotationOrder( "XYZ" )
    , guiToRaw()
    , rawToAnimatedMaps()
    , animatedMapLods()
    , psdCount( 0 )
    , psdRows()
    , psdColumns()
    , psdValues()
    , jointRows( 0 )
    , jointColumns( 0 )
    , jointGroups()
    , blendShapeLods()
    , blendShapeInputs()
    , blendShapeOutputs()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::CRigLogicDefinition( void )
    : m_content()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CRigLogicDefinition::SContent&
CRigLogicDefinition::GetContent( void ) const
{GUCEF_TRACE;
    return m_content;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicDefinition::SetContent( const SContent& content )
{GUCEF_TRACE;
    m_content = content;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicDefinition::GetJointCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_content.jointNames.size() );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;
    const SContent& c = m_content;
    const size_t rawCount = c.rawControls.size();
    const size_t inputCount = rawCount + c.psdCount;
    const size_t jointCount = c.jointNames.size();

    if ( !c.guiToRaw.HasConsistentSizes() || !c.rawToAnimatedMaps.HasConsistentSizes() )
        return Fail( problem, "a conditional table has lists of different sizes" );
    if ( !AllBelow( c.guiToRaw.inputs, c.guiControls.size() ) || !AllBelow( c.guiToRaw.outputs, rawCount ) )
        return Fail( problem, "guiToRaw refers to a control beyond its list" );
    if ( !AllBelow( c.rawToAnimatedMaps.inputs, inputCount ) || !AllBelow( c.rawToAnimatedMaps.outputs, c.animatedMaps.size() ) )
        return Fail( problem, "rawToAnimatedMaps refers beyond the controls or the animated maps" );
    if ( c.psdRows.size() != c.psdColumns.size() || c.psdRows.size() != c.psdValues.size() )
        return Fail( problem, "the PSD lists have different sizes" );
    if ( !AllBelow( c.psdRows, c.psdCount ) || !AllBelow( c.psdColumns, rawCount ) )
        return Fail( problem, "a PSD entry refers beyond the PSD values or the raw controls" );
    if ( c.jointRows != jointCount * OutputsPerJoint )
        return Fail( problem, "jointRows is not OutputsPerJoint times the joint count" );
    if ( c.jointColumns != inputCount )
        return Fail( problem, "jointColumns is not the raw control count plus the PSD count" );
    if ( c.neutralTranslations.size() != jointCount * 3 )
        return Fail( problem, "neutralTranslations needs 3 values per joint" );
    if ( c.neutralRotations.size() != jointCount * ( c.neutralRotationsAreQuaternions ? 4 : 3 ) )
        return Fail( problem, "neutralRotations needs 3 (Euler) or 4 (quaternion) values per joint" );
    MATH::TEulerOrder order = MATH::EULERORDER_XYZ;
    if ( !MATH::TFloat32EulerAngles::OrderFromName( c.rotationOrder, order ) )
        return Fail( problem, "rotationOrder is not an Euler order" );

    for ( size_t g=0; g<c.jointGroups.size(); ++g )
    {
        const SJointGroup& group = c.jointGroups[ g ];
        if ( group.values.size() != group.outputs.size() * group.inputs.size() )
            return Fail( problem, "a joint group does not hold outputs x inputs values" );
        if ( !AllBelow( group.outputs, c.jointRows ) || !AllBelow( group.inputs, c.jointColumns ) || !AllBelow( group.joints, jointCount ) )
            return Fail( problem, "a joint group refers to an output, input or joint beyond its list" );
        for ( size_t l=0; l<group.lods.size(); ++l )
            if ( group.lods[ l ] > group.outputs.size() )
                return Fail( problem, "a joint group LOD count is above its row count" );
    }

    if ( c.blendShapeInputs.size() != c.blendShapeOutputs.size() )
        return Fail( problem, "the blend shape lists have different sizes" );
    if ( !AllBelow( c.blendShapeInputs, inputCount ) || !AllBelow( c.blendShapeOutputs, c.blendShapes.size() ) )
        return Fail( problem, "a blend shape entry refers beyond the controls or the blend shapes" );
    for ( size_t l=0; l<c.blendShapeLods.size(); ++l )
        if ( c.blendShapeLods[ l ] > c.blendShapeInputs.size() )
            return Fail( problem, "a blend shape LOD count is above the entry count" );
    for ( size_t l=0; l<c.animatedMapLods.size(); ++l )
        if ( c.animatedMapLods[ l ] > c.rawToAnimatedMaps.inputs.size() )
            return Fail( problem, "an animated map LOD count is above the entry count" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::Write( CORE::CDynamicBuffer& out, CORE::CString& problem ) const
{GUCEF_TRACE;
    if ( !IsValid( problem ) )
        return false;

    const SContent& c = m_content;
    CAnimationChunkWriter file;
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteFixed32( c.lodCount );
        writer.WriteFixed32( ( c.clampRawControls ? 1u : 0u ) | ( c.neutralRotationsAreQuaternions ? 2u : 0u ) );
        writer.WriteFixed32( c.jointRows );
        writer.WriteFixed32( c.jointColumns );
        writer.WriteFixed32( c.psdCount );
        writer.WriteString( c.name );
        writer.WriteString( c.rotationOrder );
        AddChunk( file, ChunkHead, chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteStrings( writer, c.guiControls );
        CChunkListIo::WriteStrings( writer, c.rawControls );
        CChunkListIo::WriteStrings( writer, c.blendShapes );
        CChunkListIo::WriteStrings( writer, c.animatedMaps );
        CChunkListIo::WriteStrings( writer, c.jointNames );
        AddChunk( file, ChunkNames, chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteFloats( writer, c.neutralTranslations );
        CChunkListIo::WriteFloats( writer, c.neutralRotations );
        AddChunk( file, ChunkNeutral, chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        WriteTable( writer, c.guiToRaw );
        WriteTable( writer, c.rawToAnimatedMaps );
        CChunkListIo::WriteUInt16s( writer, c.animatedMapLods );
        AddChunk( file, ChunkConditional, chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteUInt16s( writer, c.psdRows );
        CChunkListIo::WriteUInt16s( writer, c.psdColumns );
        CChunkListIo::WriteFloats( writer, c.psdValues );
        AddChunk( file, ChunkPsd, chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        writer.WriteFixed32( static_cast< UInt32 >( c.jointGroups.size() ) );
        for ( size_t g=0; g<c.jointGroups.size(); ++g )
        {
            const SJointGroup& group = c.jointGroups[ g ];
            CChunkListIo::WriteUInt16s( writer, group.lods );
            CChunkListIo::WriteUInt16s( writer, group.inputs );
            CChunkListIo::WriteUInt16s( writer, group.outputs );
            CChunkListIo::WriteFloats( writer, group.values );
            CChunkListIo::WriteUInt16s( writer, group.joints );
        }
        AddChunk( file, ChunkJoints, chunk );
    }
    {
        CORE::CDynamicBuffer chunk;
        CORE::CBinaryWireWriter writer( chunk );
        CChunkListIo::WriteUInt16s( writer, c.blendShapeLods );
        CChunkListIo::WriteUInt16s( writer, c.blendShapeInputs );
        CChunkListIo::WriteUInt16s( writer, c.blendShapeOutputs );
        AddChunk( file, ChunkBlendShapes, chunk );
    }

    if ( !file.Write( Magic, VersionMajor, VersionMinor, 0, out ) )
        return Fail( problem, "the definition does not fit 32 bits" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::Read( const void* data, UInt32 size, CORE::CString& problem )
{GUCEF_TRACE;
    CAnimationChunkReader file;
    if ( !file.Open( data, size, Magic, VersionMajor, problem ) )
        return false;

    SContent c;
    const CAnimationChunkReader::SChunk* chunk = GUCEF_NULL;

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkHead, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 flags = 0;
        if ( !reader.ReadFixed32( c.lodCount ) || !reader.ReadFixed32( flags ) || !reader.ReadFixed32( c.jointRows ) ||
             !reader.ReadFixed32( c.jointColumns ) || !reader.ReadFixed32( c.psdCount ) || !reader.ReadString( c.name ) ||
             !reader.ReadString( c.rotationOrder ) )
            return Fail( problem, "the HEAD chunk is damaged" );
        c.clampRawControls = 0 != ( flags & 1 );
        c.neutralRotationsAreQuaternions = 0 != ( flags & 2 );
    }

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkNames, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadStrings( reader, c.guiControls ) || !CChunkListIo::ReadStrings( reader, c.rawControls ) || !CChunkListIo::ReadStrings( reader, c.blendShapes ) ||
             !CChunkListIo::ReadStrings( reader, c.animatedMaps ) || !CChunkListIo::ReadStrings( reader, c.jointNames ) )
            return Fail( problem, "the NAME chunk is damaged" );
    }

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkNeutral, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadFloats( reader, c.neutralTranslations ) || !CChunkListIo::ReadFloats( reader, c.neutralRotations ) )
            return Fail( problem, "the NEUT chunk is damaged" );
    }

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkConditional, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !ReadTable( reader, c.guiToRaw ) || !ReadTable( reader, c.rawToAnimatedMaps ) || !CChunkListIo::ReadUInt16s( reader, c.animatedMapLods ) )
            return Fail( problem, "the COND chunk is damaged" );
    }

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkPsd, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadUInt16s( reader, c.psdRows ) || !CChunkListIo::ReadUInt16s( reader, c.psdColumns ) || !CChunkListIo::ReadFloats( reader, c.psdValues ) )
            return Fail( problem, "the PSDS chunk is damaged" );
    }

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkJoints, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        UInt32 groupCount = 0;
        if ( !reader.ReadFixed32( groupCount ) || groupCount > reader.GetRemaining() )
            return Fail( problem, "the JNTS chunk is damaged" );
        c.jointGroups.resize( groupCount );
        for ( UInt32 g=0; g<groupCount; ++g )
        {
            SJointGroup& group = c.jointGroups[ g ];
            if ( !CChunkListIo::ReadUInt16s( reader, group.lods ) || !CChunkListIo::ReadUInt16s( reader, group.inputs ) || !CChunkListIo::ReadUInt16s( reader, group.outputs ) ||
                 !CChunkListIo::ReadFloats( reader, group.values ) || !CChunkListIo::ReadUInt16s( reader, group.joints ) )
                return Fail( problem, "the JNTS chunk is damaged" );
        }
    }

    if ( GUCEF_NULL == ( chunk = FindChunk( file, ChunkBlendShapes, problem ) ) )
        return false;
    {
        CORE::CBinaryWireReader reader( chunk->data, chunk->size );
        if ( !CChunkListIo::ReadUInt16s( reader, c.blendShapeLods ) || !CChunkListIo::ReadUInt16s( reader, c.blendShapeInputs ) || !CChunkListIo::ReadUInt16s( reader, c.blendShapeOutputs ) )
            return Fail( problem, "the BSHP chunk is damaged" );
    }

    CRigLogicDefinition candidate;
    candidate.SetContent( c );
    if ( !candidate.IsValid( problem ) )
        return false;
    m_content = c;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
