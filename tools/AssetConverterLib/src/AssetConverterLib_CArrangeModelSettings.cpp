/*
 *  AssetConverterLib: how a model is put together from parts of an asset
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

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

#include "AssetConverterLib_CArrangeModelSettings.h"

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

const Float32 LargestNumber = 1.0e9f;

/** Reads three numbers from 'minimum'; an absent list leaves the values as they are */
bool
ReadThree( const CORE::CDataNode& node, const char* name, Float32 minimum, Float32 values[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node.FindChild( name ) )
    {
        if ( !node.IsAttribute( name ) )
            return true;
        problem = CORE::CString( name ) + " has to be a list of three numbers";
        return false;
    }
    CORE::CString::StringVector given;
    node.GetValuesOfChildByName( name, given );
    bool isValid = 3 == given.size();
    for ( size_t i=0; i<given.size() && isValid; ++i )
    {
        const Float32 number = CORE::StringToFloat( given[ i ], -2.0f * LargestNumber );
        isValid = number >= minimum && number <= LargestNumber;
        if ( isValid )
            values[ i ] = number;
    }
    if ( !isValid )
        problem = CORE::CString( name ) + " has to be a list of three numbers" + ( minimum > -LargestNumber ? " from " + CORE::FloatToString( minimum ) : CORE::CString::Empty );
    return isValid;
}

/*-------------------------------------------------------------------------*/

/** Whether the pipeline gives the member to every post-processor */
bool
IsOfPipeline( const CORE::CString& name )
{GUCEF_TRACE;

    return CIAssetPostProcessor::SettingIntermediateDir == name || CIAssetPostProcessor::SettingAssetPath == name || CIAssetPostProcessor::SettingSourceHash == name;
}

/*-------------------------------------------------------------------------*/

/** Whether the settings have a member with the name; the problem names one that they do not have */
bool
IsMember( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    static const char* const names[] = { "nodes", "withoutNodes", "withoutMaterials", "clip", "turn", "origin", "fit", "scale", "stretch" };
    for ( size_t n=0; n<sizeof( names ) / sizeof( names[ 0 ] ); ++n )
        if ( name == names[ n ] )
            return true;
    problem = "there is no setting \"" + name + "\"";
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CArrangeModelSettings::CArrangeModelSettings( void )
    : m_nodes()
    , m_withoutNodes()
    , m_withoutMaterials()
    , m_hasClip( false )
    , m_origin( ORIGIN_GROUND )
    , m_scale( 1.0f )
    , m_isGiven( false )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
    {
        m_clipLow[ a ] = m_clipHigh[ a ] = m_turn[ a ] = m_originPoint[ a ] = m_fit[ a ] = 0.0f;
        m_stretch[ a ] = 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

CArrangeModelSettings::~CArrangeModelSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CArrangeModelSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    // a member that is spelled wrong would else leave the asset as it is without a word
    for ( CORE::CDataNode::TAttributeMap::const_iterator i = node.AttributeBegin(); i != node.AttributeEnd(); ++i )
    {
        if ( IsOfPipeline( (*i).first ) )
            continue;
        m_isGiven = true;
        if ( !IsMember( (*i).first, problem ) )
            return false;
    }
    for ( CORE::CDataNode::const_iterator i = node.ConstBegin(); i != node.ConstEnd(); ++i )
    {
        m_isGiven = true;
        if ( !IsMember( (*i)->GetName(), problem ) )
            return false;
    }

    node.GetValuesOfChildByName( "nodes", m_nodes );
    node.GetValuesOfChildByName( "withoutNodes", m_withoutNodes );
    node.GetValuesOfChildByName( "withoutMaterials", m_withoutMaterials );

    const CORE::CDataNode* clip = node.FindChild( "clip" );
    if ( GUCEF_NULL != clip )
    {
        m_hasClip = true;
        if ( GUCEF_NULL == clip->FindChild( "low" ) || GUCEF_NULL == clip->FindChild( "high" ) )
        {
            problem = "clip needs low and high";
            return false;
        }
        if ( !ReadThree( *clip, "low", -LargestNumber, m_clipLow, problem ) || !ReadThree( *clip, "high", -LargestNumber, m_clipHigh, problem ) )
            return false;
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( m_clipLow[ a ] < m_clipHigh[ a ] )
                continue;
            problem = "clip needs a low corner below the high one";
            return false;
        }
    }

    if ( node.IsAttribute( "turn" ) )
    {
        m_turn[ 1 ] = CORE::StringToFloat( node.GetAttributeValue( "turn" ).AsString(), 2.0f * LargestNumber );
        if ( m_turn[ 1 ] > LargestNumber )
        {
            problem = "turn has to be a number of degrees or a list of three";
            return false;
        }
    }
    else
    if ( !ReadThree( node, "turn", -LargestNumber, m_turn, problem ) )
        return false;

    if ( GUCEF_NULL != node.FindChild( "origin" ) && !node.IsAttribute( "origin" ) )
    {
        m_origin = ORIGIN_POINT;
        if ( !ReadThree( node, "origin", -LargestNumber, m_originPoint, problem ) )
            return false;
    }
    else
    {
        const CORE::CString text = node.GetAttributeValue( "origin" ).AsString( "ground", true );
        if ( text == "ground" )
            m_origin = ORIGIN_GROUND;
        else
        if ( text == "centre" )
            m_origin = ORIGIN_CENTRE;
        else
        if ( text == "source" )
            m_origin = ORIGIN_SOURCE;
        else
        {
            problem = "origin is " + text + ", it has to be ground, centre, source or a list of three numbers";
            return false;
        }
    }

    if ( !ReadThree( node, "fit", 0.0f, m_fit, problem ) || !ReadThree( node, "stretch", 0.0001f, m_stretch, problem ) )
        return false;
    if ( node.IsAttribute( "scale" ) )
    {
        m_scale = CORE::StringToFloat( node.GetAttributeValue( "scale" ).AsString(), 0.0f );
        if ( !( m_scale > 0.0f && m_scale <= LargestNumber ) )
        {
            problem = "scale has to be a number above 0";
            return false;
        }
    }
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
