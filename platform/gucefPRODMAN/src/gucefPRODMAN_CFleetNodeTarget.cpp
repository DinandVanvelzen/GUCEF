/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefPRODMAN_CFleetNodeTarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetNodeTarget::CFleetNodeTarget( void )
    : CORE::CIDataNodeSerializable()
    , product()
    , channel()
    , installedSequence( 0 )
    , installedVersion()
    , forcePush( FLEETFORCEPUSH_REFUSE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeTarget::CFleetNodeTarget( const CFleetNodeTarget& src )
    : CORE::CIDataNodeSerializable( src )
    , product( src.product )
    , channel( src.channel )
    , installedSequence( src.installedSequence )
    , installedVersion( src.installedVersion )
    , forcePush( src.forcePush )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeTarget::~CFleetNodeTarget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeTarget&
CFleetNodeTarget::operator=( const CFleetNodeTarget& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        product = src.product;
        channel = src.channel;
        installedSequence = src.installedSequence;
        installedVersion = src.installedVersion;
        forcePush = src.forcePush;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeTarget::operator==( const CFleetNodeTarget& other ) const
{GUCEF_TRACE;

    return product == other.product                     &&
           channel == other.channel                     &&
           installedSequence == other.installedSequence &&
           installedVersion == other.installedVersion   &&
           forcePush == other.forcePush;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeTarget::operator!=( const CFleetNodeTarget& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeTarget::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    domRootNode.SetAttribute( "installedSequence", installedSequence );
    domRootNode.SetAttribute( "installedVersion", installedVersion );
    domRootNode.SetAttribute( "forcePush", FleetForcePushPolicyToString( forcePush ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeTarget::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    product = domRootNode.GetAttributeValueOrChildValueByName( "product" ).AsString( CORE::CString::Empty, true );
    channel = domRootNode.GetAttributeValueOrChildValueByName( "channel" ).AsString( CORE::CString::Empty, true );
    installedSequence = domRootNode.GetAttributeValueOrChildValueByName( "installedSequence" ).AsUInt64( 0, true );
    installedVersion = domRootNode.GetAttributeValueOrChildValueByName( "installedVersion" ).AsString( CORE::CString::Empty, true );

    // a policy that cannot be read is a refusal: accepting must always be explicit
    forcePush = FLEETFORCEPUSH_REFUSE;
    CORE::CString policyText = domRootNode.GetAttributeValueOrChildValueByName( "forcePush" ).AsString( CORE::CString::Empty, true );
    bool policyKnown = policyText.IsNULLOrEmpty() || TryParseFleetForcePushPolicy( policyText, forcePush );
    return !product.IsNULLOrEmpty() && policyKnown;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetNodeTarget::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetNodeTarget( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetNodeTarget::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetNodeTarget";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
