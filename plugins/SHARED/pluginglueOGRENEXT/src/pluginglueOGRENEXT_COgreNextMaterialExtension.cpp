/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <OgreHlms.h>

#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextMaterialExtension::COgreNextMaterialExtension( void )
    : m_properties()
    , m_pieces()
    , m_usesObjectData( false )
    , m_hasBody( false )
    , m_bodyCentre( Ogre::Vector3::ZERO )
    , m_bodyHalfSize( Ogre::Vector3::ZERO )
    , m_bodyColour()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextMaterialExtension::COgreNextMaterialExtension( const COgreNextMaterialExtension& src )
    : m_properties( src.m_properties )
    , m_pieces( src.m_pieces )
    , m_usesObjectData( src.m_usesObjectData )
    , m_hasBody( src.m_hasBody )
    , m_bodyCentre( src.m_bodyCentre )
    , m_bodyHalfSize( src.m_bodyHalfSize )
    , m_bodyColour( src.m_bodyColour )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextMaterialExtension::~COgreNextMaterialExtension()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextMaterialExtension&
COgreNextMaterialExtension::operator=( const COgreNextMaterialExtension& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_properties = src.m_properties;
        m_pieces = src.m_pieces;
        m_usesObjectData = src.m_usesObjectData;
        m_hasBody = src.m_hasBody;
        m_bodyCentre = src.m_bodyCentre;
        m_bodyHalfSize = src.m_bodyHalfSize;
        m_bodyColour = src.m_bodyColour;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::SetProperty( const CORE::CString& name, Int32 value, UInt32 passes )
{GUCEF_TRACE;

    SProperty row;
    row.name = Ogre::IdString( name.C_String() );
    row.value = value;
    row.passes = passes;
    // the passes that are not in 'passes' keep the value that they have
    for ( size_t i=m_properties.size(); i>0; --i )
    {
        SProperty& other = m_properties[ i-1 ];
        if ( other.name != row.name )
            continue;
        other.passes &= ~passes;
        if ( 0 == other.passes )
            m_properties.erase( m_properties.begin() + ( i-1 ) );
    }
    m_properties.push_back( row );
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextMaterialExtension::GetProperty( const CORE::CString& name, UInt32 passes ) const
{GUCEF_TRACE;

    const Ogre::IdString id( name.C_String() );
    for ( size_t i=0; i<m_properties.size(); ++i )
        if ( id == m_properties[ i ].name && 0 != ( m_properties[ i ].passes & passes ) )
            return m_properties[ i ].value;
    return 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::SetPiece( UInt32 shaderStage, const CORE::CString& name, const CORE::CString& text, UInt32 passes )
{GUCEF_TRACE;

    if ( shaderStage >= Ogre::NumShaderTypes )
        return;
    SPiece row;
    row.name = Ogre::IdString( name.C_String() );
    row.text = text;
    row.shaderStage = shaderStage;
    row.passes = passes;
    for ( size_t i=m_pieces.size(); i>0; --i )
    {
        SPiece& other = m_pieces[ i-1 ];
        if ( other.name != row.name || other.shaderStage != shaderStage )
            continue;
        other.passes &= ~passes;
        if ( 0 == other.passes )
            m_pieces.erase( m_pieces.begin() + ( i-1 ) );
    }
    if ( !text.IsNULLOrEmpty() )
        m_pieces.push_back( row );
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::SetUsesObjectData( bool isUsed )
{GUCEF_TRACE;

    m_usesObjectData = isUsed;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMaterialExtension::GetUsesObjectData( void ) const
{GUCEF_TRACE;

    return m_usesObjectData;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::SetBody( const Ogre::Vector3& centre, const Ogre::Vector3& halfSize, const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    m_hasBody = true;
    m_bodyCentre = centre;
    m_bodyHalfSize = halfSize;
    m_bodyColour = colour;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMaterialExtension::GetBody( Ogre::Vector3& centre, Ogre::Vector3& halfSize, Ogre::ColourValue& colour ) const
{GUCEF_TRACE;

    centre = m_bodyCentre;
    halfSize = m_bodyHalfSize;
    colour = m_bodyColour;
    return m_hasBody;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMaterialExtension::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_properties.empty() && m_pieces.empty() && !m_usesObjectData && !m_hasBody;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::Clear( void )
{GUCEF_TRACE;

    m_properties.clear();
    m_pieces.clear();
    m_usesObjectData = false;
    m_hasBody = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::AddProperties( Ogre::HlmsPropertyVec& properties, UInt32 pass ) const
{GUCEF_TRACE;

    Ogre::Hlms::setProperty( properties, "gucef_extension", 1 );
    if ( m_usesObjectData )
        Ogre::Hlms::setProperty( properties, "gucef_object_data", 1 );
    for ( size_t i=0; i<m_properties.size(); ++i )
    {
        if ( 0 != ( m_properties[ i ].passes & pass ) )
            Ogre::Hlms::setProperty( properties, m_properties[ i ].name, m_properties[ i ].value );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextMaterialExtension::AddPieces( Ogre::PiecesMap* pieces, UInt32 pass ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_pieces.size(); ++i )
    {
        if ( 0 != ( m_pieces[ i ].passes & pass ) )
            pieces[ m_pieces[ i ].shaderStage ][ m_pieces[ i ].name ] = m_pieces[ i ].text.C_String();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
