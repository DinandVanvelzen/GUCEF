/*
 *  AssetConverterLib: the weights that the levels of detail of a mesh are reduced with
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

#include "AssetConverterLib_CMeshSimplifyWeights.h"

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

const UInt32 CMeshSimplifyWeights::WeightCount;

static const Float32 LargestWeight = 100.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshSimplifyWeights::CMeshSimplifyWeights( void )
{GUCEF_TRACE;

    for ( UInt32 w=0; w<WeightCount; ++w )
        m_weights[ w ] = -1.0f;
}

/*-------------------------------------------------------------------------*/

CMeshSimplifyWeights::~CMeshSimplifyWeights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifyWeights::operator==( const CMeshSimplifyWeights& other ) const
{GUCEF_TRACE;

    for ( UInt32 w=0; w<WeightCount; ++w )
        if ( m_weights[ w ] != other.m_weights[ w ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifyWeights::operator!=( const CMeshSimplifyWeights& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifyWeights::IsEmpty( void ) const
{GUCEF_TRACE;

    for ( UInt32 w=0; w<WeightCount; ++w )
        if ( m_weights[ w ] >= 0.0f )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifyWeights::IsGiven( TWeight weight ) const
{GUCEF_TRACE;

    return m_weights[ weight ] >= 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CMeshSimplifyWeights::GetWeight( TWeight weight ) const
{GUCEF_TRACE;

    return m_weights[ weight ];
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifyWeights::SetWeight( TWeight weight, Float32 value )
{GUCEF_TRACE;

    m_weights[ weight ] = value >= 0.0f ? value : -1.0f;
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifyWeights::ApplyTo( CMeshSimplifySettings& settings ) const
{GUCEF_TRACE;

    Float32* const targets[ WeightCount ] = { &settings.m_normalWeight, &settings.m_uvWeight, &settings.m_colourWeight, &settings.m_skinWeight, &settings.m_morphWeight };
    for ( UInt32 w=0; w<WeightCount; ++w )
        if ( m_weights[ w ] >= 0.0f )
            *targets[ w ] = m_weights[ w ];
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifyWeights::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    for ( UInt32 w=0; w<WeightCount; ++w )
        if ( m_weights[ w ] >= 0.0f )
            node.SetAttribute( WeightToString( (TWeight) w ), m_weights[ w ] );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifyWeights::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    bool valid = true;
    for ( UInt32 w=0; w<WeightCount; ++w )
        valid = ReadNumber( node, WeightToString( (TWeight) w ), 0.0f, LargestWeight, m_weights[ w ], problem ) && valid;

    // a member with another name would have no effect
    CORE::CString::StringSet names;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a=node.AttributeBegin(); a!=node.AttributeEnd(); ++a )
        names.insert( (*a).first );
    for ( CORE::CDataNode::const_iterator c=node.ConstBegin(); c!=node.ConstEnd(); ++c )
        names.insert( (*c)->GetName() );
    for ( UInt32 w=0; w<WeightCount; ++w )
        names.erase( WeightToString( (TWeight) w ) );
    if ( !names.empty() )
    {
        problem = *names.begin() + " is no weight, they are normalWeight, uvWeight, colourWeight, skinWeight and morphWeight";
        valid = false;
    }
    return valid;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshSimplifyWeights::WeightToString( TWeight weight )
{GUCEF_TRACE;

    switch ( weight )
    {
        case WEIGHT_NORMAL : return "normalWeight";
        case WEIGHT_UV : return "uvWeight";
        case WEIGHT_COLOUR : return "colourWeight";
        case WEIGHT_SKIN : return "skinWeight";
        case WEIGHT_MORPH : return "morphWeight";
        default : return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifyWeights::ReadNumber( const CORE::CDataNode& node, const CORE::CString& name, Float32 minimum, Float32 maximum, Float32& value, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CVariant given = node.GetAttributeValueOrChildValueByName( name );
    if ( !given.IsInitialized() )
        return true;
    const Float32 number = given.AsFloat32( minimum - 1.0f, true );
    if ( number >= minimum && number <= maximum )
    {
        value = number;
        return true;
    }
    problem = name + " is " + given.AsString() + ", it has to be from " + CORE::FloatToString( minimum ) + " to " + CORE::FloatToString( maximum );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
