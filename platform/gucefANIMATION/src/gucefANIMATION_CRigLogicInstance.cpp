/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include "gucefANIMATION_CRigLogicInstance.h"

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

const UInt32 CRigLogicInstance::InvalidIndex;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number of entries of a list of 'total' that are in use at a LOD: the LOD count, the last one past the list, all for an empty list */
size_t
CountAtLod( const CRigLogicDefinition::TUInt16Vector& lods, size_t total, UInt32 lod ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( lods.empty() )
        return total;
    const size_t count = lods[ lod < lods.size() ? lod : lods.size() - 1 ];
    return count < total ? count : total;
}

/*-------------------------------------------------------------------------*/

Float32
ClampUnit( Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicInstance::CRigLogicInstance( void )
    : m_definition( GUCEF_NULL )
    , m_guiNames()
    , m_rawNames()
    , m_guiValues()
    , m_inputs()
    , m_psdSeed()
    , m_jointDeltas()
    , m_blendShapeWeights()
    , m_animatedMapWeights()
    , m_rawFromGui( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::Bind( const CRigLogicDefinition& definition )
{GUCEF_TRACE;
    CORE::CString problem;
    m_definition = GUCEF_NULL;
    if ( !definition.IsValid( problem ) )
        return false;

    const CRigLogicDefinition::SContent& c = definition.GetContent();
    m_guiNames.clear();
    m_rawNames.clear();
    for ( size_t i=0; i<c.guiControls.size(); ++i )
        m_guiNames[ c.guiControls[ i ] ] = static_cast< UInt32 >( i );
    for ( size_t i=0; i<c.rawControls.size(); ++i )
        m_rawNames[ c.rawControls[ i ] ] = static_cast< UInt32 >( i );

    m_guiValues.assign( c.guiControls.size(), 0.0f );
    m_inputs.assign( c.rawControls.size() + c.psdCount, 0.0f );
    m_psdSeed.assign( c.psdCount, 0.0f );
    for ( size_t e=0; e<c.psdRows.size(); ++e )
        m_psdSeed[ c.psdRows[ e ] ] = 1.0f;
    m_jointDeltas.assign( c.jointRows, 0.0f );
    m_blendShapeWeights.assign( c.blendShapes.size(), 0.0f );
    m_animatedMapWeights.assign( c.animatedMaps.size(), 0.0f );
    m_rawFromGui = false;
    m_definition = &definition;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicInstance::Reset( void )
{GUCEF_TRACE;
    m_guiValues.assign( m_guiValues.size(), 0.0f );
    m_inputs.assign( m_inputs.size(), 0.0f );
    m_jointDeltas.assign( m_jointDeltas.size(), 0.0f );
    m_blendShapeWeights.assign( m_blendShapeWeights.size(), 0.0f );
    m_animatedMapWeights.assign( m_animatedMapWeights.size(), 0.0f );
    m_rawFromGui = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::FindGuiControl( const CORE::CString& name ) const
{GUCEF_TRACE;
    TNameMap::const_iterator i = m_guiNames.find( name );
    return i == m_guiNames.end() ? InvalidIndex : i->second;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::FindRawControl( const CORE::CString& name ) const
{GUCEF_TRACE;
    TNameMap::const_iterator i = m_rawNames.find( name );
    return i == m_rawNames.end() ? InvalidIndex : i->second;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetGuiControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_guiValues.size() )
        return false;
    m_guiValues[ index ] = value;
    m_rawFromGui = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetRawControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition || index >= m_definition->GetContent().rawControls.size() )
        return false;
    m_inputs[ index ] = value;
    m_rawFromGui = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetGuiControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;
    const UInt32 index = FindGuiControl( name );
    return InvalidIndex != index && SetGuiControl( index, value );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetRawControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;
    const UInt32 index = FindRawControl( name );
    return InvalidIndex != index && SetRawControl( index, value );
}

/*-------------------------------------------------------------------------*/

void
CRigLogicInstance::MapGuiToRaw( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition )
        return;
    const CRigLogicDefinition::SContent& c = m_definition->GetContent();
    const size_t rawCount = c.rawControls.size();
    for ( size_t r=0; r<rawCount; ++r )
        m_inputs[ r ] = 0.0f;

    const CRigLogicDefinition::SConditionalTable& table = c.guiToRaw;
    for ( size_t i=0; i<table.inputs.size(); ++i )
    {
        const Float32 value = m_guiValues[ table.inputs[ i ] ];
        if ( value >= table.from[ i ] && value <= table.to[ i ] )
            m_inputs[ table.outputs[ i ] ] += value * table.slope[ i ] + table.cut[ i ];
    }

    if ( c.clampRawControls )
        for ( size_t r=0; r<rawCount; ++r )
            m_inputs[ r ] = ClampUnit( m_inputs[ r ] );
}

/*-------------------------------------------------------------------------*/

void
CRigLogicInstance::Evaluate( UInt32 lod ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition )
        return;
    const CRigLogicDefinition::SContent& c = m_definition->GetContent();
    if ( m_rawFromGui )
        MapGuiToRaw();

    // PSD values: per PSD row the product of raw control times factor over its entries
    const size_t rawCount = c.rawControls.size();
    for ( size_t k=0; k<c.psdCount; ++k )
        m_inputs[ rawCount + k ] = m_psdSeed[ k ];
    for ( size_t e=0; e<c.psdRows.size(); ++e )
        m_inputs[ rawCount + c.psdRows[ e ] ] *= m_inputs[ c.psdColumns[ e ] ] * c.psdValues[ e ];

    // joints: the rows in use of every group
    for ( size_t o=0; o<m_jointDeltas.size(); ++o )
        m_jointDeltas[ o ] = 0.0f;
    for ( size_t g=0; g<c.jointGroups.size(); ++g )
    {
        const CRigLogicDefinition::SJointGroup& group = c.jointGroups[ g ];
        const size_t columns = group.inputs.size();
        const size_t rows = CountAtLod( group.lods, group.outputs.size(), lod );
        for ( size_t r=0; r<rows; ++r )
        {
            const Float32* row = columns > 0 ? &group.values[ r * columns ] : GUCEF_NULL;
            Float32 sum = 0.0f;
            for ( size_t k=0; k<columns; ++k )
                sum += row[ k ] * m_inputs[ group.inputs[ k ] ];
            m_jointDeltas[ group.outputs[ r ] ] += sum;
        }
    }

    // blend shapes: the control value of the entry
    for ( size_t b=0; b<m_blendShapeWeights.size(); ++b )
        m_blendShapeWeights[ b ] = 0.0f;
    const size_t shapeEntries = CountAtLod( c.blendShapeLods, c.blendShapeInputs.size(), lod );
    for ( size_t e=0; e<shapeEntries; ++e )
        m_blendShapeWeights[ c.blendShapeOutputs[ e ] ] = m_inputs[ c.blendShapeInputs[ e ] ];

    // animated maps: the conditional table over the inputs, limited to [ 0, 1 ]
    for ( size_t a=0; a<m_animatedMapWeights.size(); ++a )
        m_animatedMapWeights[ a ] = 0.0f;
    const CRigLogicDefinition::SConditionalTable& maps = c.rawToAnimatedMaps;
    const size_t mapEntries = CountAtLod( c.animatedMapLods, maps.inputs.size(), lod );
    for ( size_t e=0; e<mapEntries; ++e )
    {
        const Float32 value = m_inputs[ maps.inputs[ e ] ];
        if ( value >= maps.from[ e ] && value <= maps.to[ e ] )
            m_animatedMapWeights[ maps.outputs[ e ] ] += value * maps.slope[ e ] + maps.cut[ e ];
    }
    for ( size_t a=0; a<m_animatedMapWeights.size(); ++a )
        m_animatedMapWeights[ a ] = ClampUnit( m_animatedMapWeights[ a ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetGuiControlCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_guiValues.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetRawControlCount( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL == m_definition ? 0 : static_cast< UInt32 >( m_definition->GetContent().rawControls.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetPsdCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_psdSeed.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetJointCount( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL == m_definition ? 0 : m_definition->GetJointCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetBlendShapeCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_blendShapeWeights.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetAnimatedMapCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_animatedMapWeights.size() );
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetInputs( void ) const
{GUCEF_TRACE;
    return m_inputs.empty() ? GUCEF_NULL : &m_inputs[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetJointDeltas( void ) const
{GUCEF_TRACE;
    return m_jointDeltas.empty() ? GUCEF_NULL : &m_jointDeltas[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetBlendShapeWeights( void ) const
{GUCEF_TRACE;
    return m_blendShapeWeights.empty() ? GUCEF_NULL : &m_blendShapeWeights[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetAnimatedMapWeights( void ) const
{GUCEF_TRACE;
    return m_animatedMapWeights.empty() ? GUCEF_NULL : &m_animatedMapWeights[ 0 ];
}

/*-------------------------------------------------------------------------*/

const CRigLogicDefinition*
CRigLogicInstance::GetDefinition( void ) const
{GUCEF_TRACE;
    return m_definition;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
