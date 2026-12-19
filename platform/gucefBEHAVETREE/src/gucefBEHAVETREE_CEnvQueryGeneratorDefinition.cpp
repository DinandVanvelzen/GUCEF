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


#include "gucefBEHAVETREE_CEnvQueryGeneratorDefinition.h"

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

CEnvQueryGeneratorDefinition::CEnvQueryGeneratorDefinition( void )
    : m_generatorType( ENVQUERYGENERATOR_DONUT )
    , m_centerContext( ENVQUERYCONTEXT_QUERIER )
    , m_centerLocation()
    , m_innerRadius( 300.0f )
    , m_outerRadius( 1000.0f )
    , m_ringCount( 3 )
    , m_pointsPerRing( 8 )
    , m_spiralPatternUsed( false )
    , m_arcDirection( 0.0f )
    , m_arcAngle( 360.0f )
    , m_gridSize( 500.0f )
    , m_spaceBetween( 100.0f )
    , m_circleRadius( 1000.0f )
    , m_numberOfPoints( 0 )
    , m_pathDistance( 0.0f )
    , m_className()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TEnvQueryGeneratorType
CEnvQueryGeneratorDefinition::GetGeneratorType( void ) const
{GUCEF_TRACE;

    return m_generatorType;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetGeneratorType( const TEnvQueryGeneratorType value )
{GUCEF_TRACE;

    m_generatorType = value;
}

/*-------------------------------------------------------------------------*/

TEnvQueryContextType
CEnvQueryGeneratorDefinition::GetCenterContext( void ) const
{GUCEF_TRACE;

    return m_centerContext;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetCenterContext( const TEnvQueryContextType value )
{GUCEF_TRACE;

    m_centerContext = value;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CEnvQueryGeneratorDefinition::GetCenterLocation( void ) const
{GUCEF_TRACE;

    return m_centerLocation;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetCenterLocation( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    m_centerLocation = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryGeneratorDefinition::GetInnerRadius( void ) const
{GUCEF_TRACE;

    return m_innerRadius;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetInnerRadius( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_innerRadius = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryGeneratorDefinition::GetOuterRadius( void ) const
{GUCEF_TRACE;

    return m_outerRadius;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetOuterRadius( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_outerRadius = value;
}

/*-------------------------------------------------------------------------*/

Int32
CEnvQueryGeneratorDefinition::GetRingCount( void ) const
{GUCEF_TRACE;

    return m_ringCount;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetRingCount( const Int32 value )
{GUCEF_TRACE;

    m_ringCount = value;
}

/*-------------------------------------------------------------------------*/

Int32
CEnvQueryGeneratorDefinition::GetPointsPerRing( void ) const
{GUCEF_TRACE;

    return m_pointsPerRing;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetPointsPerRing( const Int32 value )
{GUCEF_TRACE;

    m_pointsPerRing = value;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryGeneratorDefinition::IsSpiralPatternUsed( void ) const
{GUCEF_TRACE;

    return m_spiralPatternUsed;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetSpiralPatternUsed( const bool value )
{GUCEF_TRACE;

    m_spiralPatternUsed = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryGeneratorDefinition::GetArcDirection( void ) const
{GUCEF_TRACE;

    return m_arcDirection;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetArcDirection( const Float32 value )
{GUCEF_TRACE;

    m_arcDirection = value;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryGeneratorDefinition::GetArcAngle( void ) const
{GUCEF_TRACE;

    return m_arcAngle;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetArcAngle( const Float32 value )
{GUCEF_TRACE;

    m_arcAngle = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryGeneratorDefinition::GetGridSize( void ) const
{GUCEF_TRACE;

    return m_gridSize;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetGridSize( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_gridSize = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryGeneratorDefinition::GetSpaceBetween( void ) const
{GUCEF_TRACE;

    return m_spaceBetween;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetSpaceBetween( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_spaceBetween = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryGeneratorDefinition::GetCircleRadius( void ) const
{GUCEF_TRACE;

    return m_circleRadius;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetCircleRadius( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_circleRadius = value;
}

/*-------------------------------------------------------------------------*/

Int32
CEnvQueryGeneratorDefinition::GetNumberOfPoints( void ) const
{GUCEF_TRACE;

    return m_numberOfPoints;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetNumberOfPoints( const Int32 value )
{GUCEF_TRACE;

    m_numberOfPoints = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryFloatValue&
CEnvQueryGeneratorDefinition::GetPathDistance( void ) const
{GUCEF_TRACE;

    return m_pathDistance;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetPathDistance( const CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    m_pathDistance = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CEnvQueryGeneratorDefinition::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryGeneratorDefinition::SetClassName( const CString& value )
{GUCEF_TRACE;

    m_className = value;
}

/*-------------------------------------------------------------------------*/


bool
CEnvQueryGeneratorDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return node.SetAttribute( "type", CBehaveEnumNames::ToString( m_generatorType ) ) &&
           CBehaveConfigSupport::WriteText( node, "center", CBehaveEnumNames::ToString( m_centerContext ), "querier" ) &&
           CBehaveConfigSupport::WriteVector( node, "centerLocation", m_centerLocation, MATH::TFloat32Vector3D() ) &&
           m_innerRadius.Write( node, "innerRadius", 300.0f ) &&
           m_outerRadius.Write( node, "outerRadius", 1000.0f ) &&
           CBehaveConfigSupport::WriteInt32( node, "numberOfRings", m_ringCount, 3 ) &&
           CBehaveConfigSupport::WriteInt32( node, "pointsPerRing", m_pointsPerRing, 8 ) &&
           CBehaveConfigSupport::WriteBool( node, "useSpiralPattern", m_spiralPatternUsed, false ) &&
           CBehaveConfigSupport::WriteFloat( node, "arcDirection", m_arcDirection, 0.0f ) &&
           CBehaveConfigSupport::WriteFloat( node, "arcAngle", m_arcAngle, 360.0f ) &&
           m_gridSize.Write( node, "gridSize", 500.0f ) &&
           m_spaceBetween.Write( node, "spaceBetween", 100.0f ) &&
           m_circleRadius.Write( node, "circleRadius", 1000.0f ) &&
           CBehaveConfigSupport::WriteInt32( node, "numberOfPoints", m_numberOfPoints, 0 ) &&
           m_pathDistance.Write( node, "pathDistance", 0.0f ) &&
           CBehaveConfigSupport::WriteString( node, "class", m_className );
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryGeneratorDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CString typeName = CBehaveConfigSupport::ReadString( node, "type" );
    const CString centerName = CBehaveConfigSupport::ReadString( node, "center", "querier" );
    TEnvQueryGeneratorType generatorType = ENVQUERYGENERATOR_DONUT;
    TEnvQueryContextType centerContext = ENVQUERYCONTEXT_QUERIER;
    if ( !CBehaveEnumNames::FromString( typeName, generatorType ) || !CBehaveEnumNames::FromString( centerName, centerContext ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryGeneratorDefinition: the generator type \"" << typeName << "\" or the center \"" << centerName << "\" is not known" );
        return false;
    }

    m_generatorType = generatorType;
    m_centerContext = centerContext;
    m_centerLocation = CBehaveConfigSupport::ReadVector( node, "centerLocation", MATH::TFloat32Vector3D() );
    m_innerRadius.Read( node, "innerRadius", 300.0f );
    m_outerRadius.Read( node, "outerRadius", 1000.0f );
    m_ringCount = CBehaveConfigSupport::ReadInt32( node, "numberOfRings", 3 );
    m_pointsPerRing = CBehaveConfigSupport::ReadInt32( node, "pointsPerRing", 8 );
    m_spiralPatternUsed = CBehaveConfigSupport::ReadBool( node, "useSpiralPattern", false );
    m_arcDirection = CBehaveConfigSupport::ReadFloat( node, "arcDirection", 0.0f );
    m_arcAngle = CBehaveConfigSupport::ReadFloat( node, "arcAngle", 360.0f );
    m_gridSize.Read( node, "gridSize", 500.0f );
    m_spaceBetween.Read( node, "spaceBetween", 100.0f );
    m_circleRadius.Read( node, "circleRadius", 1000.0f );
    m_numberOfPoints = CBehaveConfigSupport::ReadInt32( node, "numberOfPoints", 0 );
    m_pathDistance.Read( node, "pathDistance", 0.0f );
    m_className = CBehaveConfigSupport::ReadString( node, "class" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryGeneratorDefinition::operator==( const CEnvQueryGeneratorDefinition& other ) const
{GUCEF_TRACE;

    return m_generatorType == other.m_generatorType && m_centerContext == other.m_centerContext && m_centerLocation == other.m_centerLocation &&
           m_innerRadius == other.m_innerRadius && m_outerRadius == other.m_outerRadius && m_ringCount == other.m_ringCount &&
           m_pointsPerRing == other.m_pointsPerRing && m_spiralPatternUsed == other.m_spiralPatternUsed &&
           m_arcDirection == other.m_arcDirection && m_arcAngle == other.m_arcAngle && m_gridSize == other.m_gridSize &&
           m_spaceBetween == other.m_spaceBetween && m_circleRadius == other.m_circleRadius &&
           m_numberOfPoints == other.m_numberOfPoints && m_pathDistance == other.m_pathDistance && m_className == other.m_className;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryGeneratorDefinition::operator!=( const CEnvQueryGeneratorDefinition& other ) const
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
