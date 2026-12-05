/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CDrawingParameters.h"
#include "gucefVECTORGFX_CSvgPathData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingParameters::CDrawingParameters( void )
    : m_values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingParameters::~CDrawingParameters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDrawingParameters::Clear( void )
{GUCEF_TRACE;

    m_values.clear();
}

/*-------------------------------------------------------------------------*/

void
CDrawingParameters::Set( const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    m_values[ name ] = value;
}

/*-------------------------------------------------------------------------*/

void
CDrawingParameters::SetNumber( const CORE::CString& name, Float64 value )
{GUCEF_TRACE;

    m_values[ name ] = CSvgPathData::FormatNumber( value, 6 );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingParameters::Has( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_values.find( name ) != m_values.end();
}

/*-------------------------------------------------------------------------*/

bool
CDrawingParameters::Get( const CORE::CString& name, CORE::CString& value ) const
{GUCEF_TRACE;

    TParameterMap::const_iterator i = m_values.find( name );
    if ( i == m_values.end() )
        return false;
    value = i->second;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawingParameters::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_values.size();
}

/*-------------------------------------------------------------------------*/

const CDrawingParameters::TParameterMap&
CDrawingParameters::GetMap( void ) const
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

void
CDrawingParameters::Merge( const CDrawingParameters& other )
{GUCEF_TRACE;

    for ( TParameterMap::const_iterator i = other.m_values.begin(); i != other.m_values.end(); ++i )
        m_values[ i->first ] = i->second;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingParameters::operator==( const CDrawingParameters& other ) const
{GUCEF_TRACE;

    return m_values == other.m_values;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingParameters::Write( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    for ( TParameterMap::const_iterator i = m_values.begin(); i != m_values.end(); ++i )
        node.SetAttribute( i->first, CORE::CVariant( i->second ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingParameters::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<node.GetAttCount(); ++i )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = node.GetAttribute( i );
        if ( GUCEF_NULL != attribute )
            m_values[ attribute->first ] = attribute->second.AsString();
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
