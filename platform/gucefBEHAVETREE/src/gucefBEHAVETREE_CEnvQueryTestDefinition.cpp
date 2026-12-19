/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CEnvQueryTestDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEnvQueryTestDefinition::CEnvQueryTestDefinition( void )
    : m_testType( ENVQUERYTEST_DISTANCE )
    , m_name()
    , m_purpose( ENVQUERYPURPOSE_FILTER_AND_SCORE )
    , m_filterType( ENVQUERYFILTER_RANGE )
    , m_minValue()
    , m_maxValue()
    , m_matchValue( true )
    , m_scoringEquation( ENVQUERYSCORING_LINEAR )
    , m_scoringFactor( 1.0f )
    , m_clampMinType( ENVQUERYCLAMP_NONE )
    , m_clampMin( 0.0f )
    , m_clampMaxType( ENVQUERYCLAMP_NONE )
    , m_clampMax( 0.0f )
    , m_contextType( ENVQUERYCONTEXT_QUERIER )
    , m_contextLocation()
    , m_distanceMode( ENVQUERYDISTANCE_3D )
    , m_direction( MATH::TFloat32Vector3D::UnitX() )
    , m_dotAbsolute( false )
    , m_heightOffset( 0.0f )
    , m_pathMode( ENVQUERYPATH_EXISTS )
    , m_parameters( CString( "parameters" ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TEnvQueryTestType
CEnvQueryTestDefinition::GetTestType( void ) const
{GUCEF_TRACE;

    return m_testType;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetTestType( const TEnvQueryTestType value )
{GUCEF_TRACE;

    m_testType = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CEnvQueryTestDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetName( const CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryTestPurpose
CEnvQueryTestDefinition::GetPurpose( void ) const
{GUCEF_TRACE;

    return m_purpose;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetPurpose( const TEnvQueryTestPurpose value )
{GUCEF_TRACE;

    m_purpose = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryFilterType
CEnvQueryTestDefinition::GetFilterType( void ) const
{GUCEF_TRACE;

    return m_filterType;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetFilterType( const TEnvQueryFilterType value )
{GUCEF_TRACE;

    m_filterType = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryTestDefinition::GetMinValue( void ) const
{GUCEF_TRACE;

    return m_minValue;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetMinValue( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_minValue = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryTestDefinition::GetMaxValue( void ) const
{GUCEF_TRACE;

    return m_maxValue;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetMaxValue( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_maxValue = value;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryTestDefinition::IsMatchValue( void ) const
{GUCEF_TRACE;

    return m_matchValue;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetMatchValue( const bool value )
{GUCEF_TRACE;

    m_matchValue = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryScoringEquation
CEnvQueryTestDefinition::GetScoringEquation( void ) const
{GUCEF_TRACE;

    return m_scoringEquation;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetScoringEquation( const TEnvQueryScoringEquation value )
{GUCEF_TRACE;

    m_scoringEquation = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryTestDefinition::GetScoringFactor( void ) const
{GUCEF_TRACE;

    return m_scoringFactor;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetScoringFactor( const Float32 value )
{GUCEF_TRACE;

    m_scoringFactor = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryClampType
CEnvQueryTestDefinition::GetClampMinType( void ) const
{GUCEF_TRACE;

    return m_clampMinType;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetClampMinType( const TEnvQueryClampType value )
{GUCEF_TRACE;

    m_clampMinType = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryTestDefinition::GetClampMin( void ) const
{GUCEF_TRACE;

    return m_clampMin;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetClampMin( const Float32 value )
{GUCEF_TRACE;

    m_clampMin = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryClampType
CEnvQueryTestDefinition::GetClampMaxType( void ) const
{GUCEF_TRACE;

    return m_clampMaxType;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetClampMaxType( const TEnvQueryClampType value )
{GUCEF_TRACE;

    m_clampMaxType = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryTestDefinition::GetClampMax( void ) const
{GUCEF_TRACE;

    return m_clampMax;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetClampMax( const Float32 value )
{GUCEF_TRACE;

    m_clampMax = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryContextType
CEnvQueryTestDefinition::GetContextType( void ) const
{GUCEF_TRACE;

    return m_contextType;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetContextType( const TEnvQueryContextType value )
{GUCEF_TRACE;

    m_contextType = value;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CEnvQueryTestDefinition::GetContextLocation( void ) const
{GUCEF_TRACE;

    return m_contextLocation;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetContextLocation( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    m_contextLocation = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryDistanceMode
CEnvQueryTestDefinition::GetDistanceMode( void ) const
{GUCEF_TRACE;

    return m_distanceMode;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetDistanceMode( const TEnvQueryDistanceMode value )
{GUCEF_TRACE;

    m_distanceMode = value;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CEnvQueryTestDefinition::GetDirection( void ) const
{GUCEF_TRACE;

    return m_direction;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetDirection( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    m_direction = value;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryTestDefinition::IsDotAbsolute( void ) const
{GUCEF_TRACE;

    return m_dotAbsolute;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetDotAbsolute( const bool value )
{GUCEF_TRACE;

    m_dotAbsolute = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryTestDefinition::GetHeightOffset( void ) const
{GUCEF_TRACE;

    return m_heightOffset;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetHeightOffset( const Float32 value )
{GUCEF_TRACE;

    m_heightOffset = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryPathMode
CEnvQueryTestDefinition::GetPathMode( void ) const
{GUCEF_TRACE;

    return m_pathMode;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetPathMode( const TEnvQueryPathMode value )
{GUCEF_TRACE;

    m_pathMode = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CEnvQueryTestDefinition::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryTestDefinition::SetParameters( const CORE::CDataNode& value )
{GUCEF_TRACE;

    m_parameters = value;
}

/*-------------------------------------------------------------------------*/


bool
CEnvQueryTestDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return node.SetAttribute( "type", CBehaveEnumNames::ToString( m_testType ) ) &&
           CBehaveConfigSupport::WriteString( node, "name", m_name ) &&
           CBehaveConfigSupport::WriteText( node, "purpose", CBehaveEnumNames::ToString( m_purpose ), "filterAndScore" ) &&
           CBehaveConfigSupport::WriteText( node, "filterType", CBehaveEnumNames::ToString( m_filterType ), "range" ) &&
           m_minValue.Write( node, "floatValueMin", 0.0f ) &&
           m_maxValue.Write( node, "floatValueMax", 0.0f ) &&
           CBehaveConfigSupport::WriteBool( node, "boolMatch", m_matchValue, true ) &&
           CBehaveConfigSupport::WriteText( node, "scoringEquation", CBehaveEnumNames::ToString( m_scoringEquation ), "linear" ) &&
           CBehaveConfigSupport::WriteFloat( node, "scoringFactor", m_scoringFactor, 1.0f ) &&
           CBehaveConfigSupport::WriteText( node, "clampMinType", CBehaveEnumNames::ToString( m_clampMinType ), "none" ) &&
           CBehaveConfigSupport::WriteFloat( node, "clampMin", m_clampMin, 0.0f ) &&
           CBehaveConfigSupport::WriteText( node, "clampMaxType", CBehaveEnumNames::ToString( m_clampMaxType ), "none" ) &&
           CBehaveConfigSupport::WriteFloat( node, "clampMax", m_clampMax, 0.0f ) &&
           CBehaveConfigSupport::WriteText( node, "context", CBehaveEnumNames::ToString( m_contextType ), "querier" ) &&
           CBehaveConfigSupport::WriteVector( node, "contextLocation", m_contextLocation, MATH::TFloat32Vector3D() ) &&
           CBehaveConfigSupport::WriteText( node, "distanceMode", CBehaveEnumNames::ToString( m_distanceMode ), "distance3D" ) &&
           CBehaveConfigSupport::WriteVector( node, "direction", m_direction, MATH::TFloat32Vector3D::UnitX() ) &&
           CBehaveConfigSupport::WriteBool( node, "dotAbsolute", m_dotAbsolute, false ) &&
           CBehaveConfigSupport::WriteFloat( node, "heightOffset", m_heightOffset, 0.0f ) &&
           CBehaveConfigSupport::WriteText( node, "pathMode", CBehaveEnumNames::ToString( m_pathMode ), "exists" ) &&
           CBehaveConfigSupport::WriteTree( node, "parameters", m_parameters );
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryTestDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CEnvQueryTestDefinition parsed;
    const CString names[] = { CBehaveConfigSupport::ReadString( node, "type" )                               ,
                              CBehaveConfigSupport::ReadString( node, "purpose", "filterAndScore" )          ,
                              CBehaveConfigSupport::ReadString( node, "filterType", "range" )                ,
                              CBehaveConfigSupport::ReadString( node, "scoringEquation", "linear" )          ,
                              CBehaveConfigSupport::ReadString( node, "clampMinType", "none" )               ,
                              CBehaveConfigSupport::ReadString( node, "clampMaxType", "none" )               ,
                              CBehaveConfigSupport::ReadString( node, "context", "querier" )                 ,
                              CBehaveConfigSupport::ReadString( node, "distanceMode", "distance3D" )         ,
                              CBehaveConfigSupport::ReadString( node, "pathMode", "exists" )                 };
    if ( !CBehaveEnumNames::FromString( names[ 0 ], parsed.m_testType ) || !CBehaveEnumNames::FromString( names[ 1 ], parsed.m_purpose ) ||
         !CBehaveEnumNames::FromString( names[ 2 ], parsed.m_filterType ) || !CBehaveEnumNames::FromString( names[ 3 ], parsed.m_scoringEquation ) ||
         !CBehaveEnumNames::FromString( names[ 4 ], parsed.m_clampMinType ) || !CBehaveEnumNames::FromString( names[ 5 ], parsed.m_clampMaxType ) ||
         !CBehaveEnumNames::FromString( names[ 6 ], parsed.m_contextType ) || !CBehaveEnumNames::FromString( names[ 7 ], parsed.m_distanceMode ) ||
         !CBehaveEnumNames::FromString( names[ 8 ], parsed.m_pathMode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryTestDefinition: the test \"" << CBehaveConfigSupport::ReadString( node, "name" ) << "\" has a member of a kind that is not known" );
        return false;
    }

    parsed.m_name = CBehaveConfigSupport::ReadString( node, "name" );
    parsed.m_minValue.Read( node, "floatValueMin", 0.0f );
    parsed.m_maxValue.Read( node, "floatValueMax", 0.0f );
    parsed.m_matchValue = CBehaveConfigSupport::ReadBool( node, "boolMatch", true );
    parsed.m_scoringFactor = CBehaveConfigSupport::ReadFloat( node, "scoringFactor", 1.0f );
    parsed.m_clampMin = CBehaveConfigSupport::ReadFloat( node, "clampMin", 0.0f );
    parsed.m_clampMax = CBehaveConfigSupport::ReadFloat( node, "clampMax", 0.0f );
    parsed.m_contextLocation = CBehaveConfigSupport::ReadVector( node, "contextLocation", MATH::TFloat32Vector3D() );
    parsed.m_direction = CBehaveConfigSupport::ReadVector( node, "direction", MATH::TFloat32Vector3D::UnitX() );
    parsed.m_dotAbsolute = CBehaveConfigSupport::ReadBool( node, "dotAbsolute", false );
    parsed.m_heightOffset = CBehaveConfigSupport::ReadFloat( node, "heightOffset", 0.0f );
    CBehaveConfigSupport::ReadTree( node, "parameters", parsed.m_parameters );
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryTestDefinition::operator==( const CEnvQueryTestDefinition& other ) const
{GUCEF_TRACE;

    return m_testType == other.m_testType && m_name == other.m_name && m_purpose == other.m_purpose && m_filterType == other.m_filterType &&
           m_minValue == other.m_minValue && m_maxValue == other.m_maxValue && m_matchValue == other.m_matchValue &&
           m_scoringEquation == other.m_scoringEquation && m_scoringFactor == other.m_scoringFactor &&
           m_clampMinType == other.m_clampMinType && m_clampMin == other.m_clampMin && m_clampMaxType == other.m_clampMaxType &&
           m_clampMax == other.m_clampMax && m_contextType == other.m_contextType && m_contextLocation == other.m_contextLocation &&
           m_distanceMode == other.m_distanceMode && m_direction == other.m_direction && m_dotAbsolute == other.m_dotAbsolute &&
           m_heightOffset == other.m_heightOffset && m_pathMode == other.m_pathMode && m_parameters == other.m_parameters;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryTestDefinition::operator!=( const CEnvQueryTestDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
