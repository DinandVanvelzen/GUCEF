/*
 *  gucefSFX: The description of a baked impostor atlas (".gupimpostor.<codec>")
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

#include "gucefSFX_CImpostorDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CImpostorDefinition::FormatName = "gupimpostor";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
WriteVector( CORE::CDataNode& parent, const char* name, const CImpostorMath::TVector3& vector )
{GUCEF_TRACE;

    CORE::CDataNode* list = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    return GUCEF_NULL != list && GUCEF_NULL != list->AddValueAsChild( CORE::CVariant( vector.x ) ) && GUCEF_NULL != list->AddValueAsChild( CORE::CVariant( vector.y ) ) &&
           GUCEF_NULL != list->AddValueAsChild( CORE::CVariant( vector.z ) );
}

/*-------------------------------------------------------------------------*/

bool
ReadVector( const CORE::CDataNode& parent, const char* name, CImpostorMath::TVector3& vector )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector values;
    if ( !parent.GetValuesOfChildByName( name, values ) || 3 != values.size() )
        return false;
    vector = CImpostorMath::TVector3( values[ 0 ].AsFloat32( 0.0f ), values[ 1 ].AsFloat32( 0.0f ), values[ 2 ].AsFloat32( 0.0f ) );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImpostorDefinition::CImpostorDefinition( void )
    : m_name()
    , m_mapping( CImpostorMath::MAPPING_HEMI_OCTAHEDRAL )
    , m_framesPerSide( 8 )
    , m_atlasSize( 0 )
    , m_albedoAlpha()
    , m_normalDepth()
    , m_centre()
    , m_radius( 1.0f )
    , m_alphaCutoff( 0.0f )
    , m_hasBody( false )
    , m_bodyCentre()
    , m_bodyHalfSize()
    , m_bodyColour()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CImpostorDefinition::Serialize( CORE::CDataNode& document ) const
{GUCEF_TRACE;

    if ( !document.SetAttribute( "format", CORE::CString( FormatName ) )                         ||
         !document.SetAttribute( "version", FormatVersion )                                      ||
         !document.SetAttribute( "name", m_name )                                                ||
         !document.SetAttribute( "mapping", CORE::CString( CImpostorMath::GetMappingName( m_mapping ) ) ) ||
         !document.SetAttribute( "framesPerSide", m_framesPerSide )                              ||
         !document.SetAttribute( "atlasSize", m_atlasSize )                                      ||
         !document.SetAttribute( "albedoAlpha", m_albedoAlpha )                                  ||
         !document.SetAttribute( "normalDepth", m_normalDepth )                                  ||
         !document.SetAttribute( "radius", m_radius )                                            ||
         !document.SetAttribute( "alphaCutoff", m_alphaCutoff )                                  )
        return false;
    if ( !WriteVector( document, "centre", m_centre ) )
        return false;
    if ( !m_hasBody )
        return true;
    CORE::CDataNode* body = document.AddChild( "body", GUCEF_DATATYPE_OBJECT );
    return GUCEF_NULL != body && WriteVector( *body, "centre", m_bodyCentre ) && WriteVector( *body, "halfSize", m_bodyHalfSize ) && WriteVector( *body, "colour", m_bodyColour );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorDefinition::Deserialize( const CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    if ( CORE::CString( FormatName ) != document.GetAttributeValueOrChildValueByName( "format" ).AsString() )
    {
        problem = "the document is no \"gupimpostor\" document";
        return false;
    }
    const UInt32 version = document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 );
    if ( version != FormatVersion )
    {
        problem = "the version " + CORE::ToString( version ) + " of the document is not known (known: 1)";
        return false;
    }
    const CORE::CString mapping = document.GetAttributeValueOrChildValueByName( "mapping" ).AsString( "hemiOctahedral" );
    if ( !CImpostorMath::ParseMapping( mapping, m_mapping ) )
    {
        problem = "the mapping \"" + mapping + "\" is not known (known: hemiOctahedral, octahedral)";
        return false;
    }
    m_name = document.GetAttributeValueOrChildValueByName( "name" ).AsString();
    m_framesPerSide = document.GetAttributeValueOrChildValueByName( "framesPerSide" ).AsUInt32( 0 );
    m_atlasSize = document.GetAttributeValueOrChildValueByName( "atlasSize" ).AsUInt32( 0 );
    m_albedoAlpha = document.GetAttributeValueOrChildValueByName( "albedoAlpha" ).AsString();
    m_normalDepth = document.GetAttributeValueOrChildValueByName( "normalDepth" ).AsString();
    m_radius = document.GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( 0.0f );
    m_alphaCutoff = document.GetAttributeValueOrChildValueByName( "alphaCutoff" ).AsFloat32( 0.0f );
    if ( !ReadVector( document, "centre", m_centre ) )
    {
        problem = "the centre is not a list of 3 numbers";
        return false;
    }
    const CORE::CDataNode* body = document.FindChild( "body" );
    m_hasBody = GUCEF_NULL != body;
    if ( m_hasBody && ( !ReadVector( *body, "centre", m_bodyCentre ) || !ReadVector( *body, "halfSize", m_bodyHalfSize ) || !ReadVector( *body, "colour", m_bodyColour ) ) )
    {
        problem = "the centre, the halfSize and the colour of the body are not lists of 3 numbers";
        return false;
    }
    return IsValid( problem );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorDefinition::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( 0 == m_framesPerSide )
    {
        problem = "framesPerSide is 0";
        return false;
    }
    if ( !( m_radius > 0.0f ) )
    {
        problem = "the radius is not greater than 0";
        return false;
    }
    if ( m_alphaCutoff < 0.0f || m_alphaCutoff > 1.0f )
    {
        problem = "alphaCutoff is outside 0..1";
        return false;
    }
    if ( m_hasBody && ( m_bodyHalfSize.x < 0.0f || m_bodyHalfSize.y < 0.0f || m_bodyHalfSize.z < 0.0f ) )
    {
        problem = "the halfSize of the body is below 0";
        return false;
    }
    if ( m_albedoAlpha.IsNULLOrEmpty() )
    {
        problem = "there is no albedoAlpha texture";
        return false;
    }
    if ( 0 != m_atlasSize && 0 != m_atlasSize % m_framesPerSide )
    {
        problem = "atlasSize " + CORE::ToString( m_atlasSize ) + " is not a multiple of framesPerSide " + CORE::ToString( m_framesPerSide );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImpostorDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetMapping( CImpostorMath::TMapping mapping )
{GUCEF_TRACE;

    m_mapping = mapping;
}

/*-------------------------------------------------------------------------*/

CImpostorMath::TMapping
CImpostorDefinition::GetMapping( void ) const
{GUCEF_TRACE;

    return m_mapping;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetFramesPerSide( UInt32 frames )
{GUCEF_TRACE;

    m_framesPerSide = frames;
}

/*-------------------------------------------------------------------------*/

UInt32
CImpostorDefinition::GetFramesPerSide( void ) const
{GUCEF_TRACE;

    return m_framesPerSide;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetAtlasSize( UInt32 texels )
{GUCEF_TRACE;

    m_atlasSize = texels;
}

/*-------------------------------------------------------------------------*/

UInt32
CImpostorDefinition::GetAtlasSize( void ) const
{GUCEF_TRACE;

    return m_atlasSize;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetAlbedoAlphaTexture( const CORE::CString& texture )
{GUCEF_TRACE;

    m_albedoAlpha = texture;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImpostorDefinition::GetAlbedoAlphaTexture( void ) const
{GUCEF_TRACE;

    return m_albedoAlpha;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetNormalDepthTexture( const CORE::CString& texture )
{GUCEF_TRACE;

    m_normalDepth = texture;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImpostorDefinition::GetNormalDepthTexture( void ) const
{GUCEF_TRACE;

    return m_normalDepth;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetCentre( const CImpostorMath::TVector3& centre )
{GUCEF_TRACE;

    m_centre = centre;
}

/*-------------------------------------------------------------------------*/

const CImpostorMath::TVector3&
CImpostorDefinition::GetCentre( void ) const
{GUCEF_TRACE;

    return m_centre;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetRadius( Float32 radius )
{GUCEF_TRACE;

    m_radius = radius;
}

/*-------------------------------------------------------------------------*/

Float32
CImpostorDefinition::GetRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetAlphaCutoff( Float32 cutoff )
{GUCEF_TRACE;

    m_alphaCutoff = cutoff;
}

/*-------------------------------------------------------------------------*/

Float32
CImpostorDefinition::GetAlphaCutoff( void ) const
{GUCEF_TRACE;

    return m_alphaCutoff;
}

/*-------------------------------------------------------------------------*/

void
CImpostorDefinition::SetBody( const CImpostorMath::TVector3& centre, const CImpostorMath::TVector3& halfSize, const CImpostorMath::TVector3& linearColour )
{GUCEF_TRACE;

    m_hasBody = true;
    m_bodyCentre = centre;
    m_bodyHalfSize = halfSize;
    m_bodyColour = linearColour;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorDefinition::HasBody( void ) const
{GUCEF_TRACE;

    return m_hasBody;
}

/*-------------------------------------------------------------------------*/

const CImpostorMath::TVector3&
CImpostorDefinition::GetBodyCentre( void ) const
{GUCEF_TRACE;

    return m_bodyCentre;
}

/*-------------------------------------------------------------------------*/

const CImpostorMath::TVector3&
CImpostorDefinition::GetBodyHalfSize( void ) const
{GUCEF_TRACE;

    return m_bodyHalfSize;
}

/*-------------------------------------------------------------------------*/

const CImpostorMath::TVector3&
CImpostorDefinition::GetBodyColour( void ) const
{GUCEF_TRACE;

    return m_bodyColour;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
