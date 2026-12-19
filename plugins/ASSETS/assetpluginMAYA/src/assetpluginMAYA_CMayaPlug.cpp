/*
 *  assetpluginMAYA: CMayaPlug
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

#include <string.h>
#include <stdlib.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaPlug.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

// the long names of the attributes that the importer reads, each with its short name
static const char* const Aliases[][ 2 ] =
{
    { "translate", "t" }, { "translateX", "tx" }, { "translateY", "ty" }, { "translateZ", "tz" },
    { "rotate", "r" }, { "rotateX", "rx" }, { "rotateY", "ry" }, { "rotateZ", "rz" },
    { "scale", "s" }, { "scaleX", "sx" }, { "scaleY", "sy" }, { "scaleZ", "sz" },
    { "rotateOrder", "ro" }, { "rotatePivot", "rp" }, { "scalePivot", "sp" }, { "rotatePivotTranslate", "rpt" },
    { "scalePivotTranslate", "spt" }, { "shear", "sh" }, { "rotateAxis", "ra" }, { "jointOrient", "jo" },
    { "inheritsTransform", "it" }, { "visibility", "v" }, { "intermediateObject", "io" }, { "worldMatrix", "wm" },
    { "outColor", "oc" }, { "outAlpha", "oa" }, { "outTransparency", "ot" }, { "outValue", "ov" }, { "output", "o" },
    { "color", "c" }, { "transparency", "it" }, { "incandescence", "ic" }, { "ambientColor", "ambc" },
    { "specularColor", "sc" }, { "fileTextureName", "ftn" }, { "surfaceShader", "ss" }, { "dagSetMembers", "dsm" },
    { "instObjGroups", "iog" }, { "objectGroups", "og" }, { "inMesh", "i" }, { "outMesh", "o" }, { "worldMesh", "w" },
    { "inputGeometry", "ig" }, { "outputGeometry", "og" }, { "weightList", "wl" }, { "weights", "w" },
    { "matrix", "ma" }, { "bindPreMatrix", "pm" }, { "keyTimeValue", "ktv" }, { "focalLength", "fl" },
    { "nearClipPlane", "ncp" }, { "farClipPlane", "fcp" }, { "orthographic", "o" }, { "orthographicWidth", "ow" },
    { "horizontalFilmAperture", "hfa" }, { "verticalFilmAperture", "vfa" }, { "fStop", "fs" }, { "focusDistance", "fd" },
    { "baseColor", "bc" }, { "base", "b" }, { "metalness", "m" }, { "specularRoughness", "sr" }, { "emissionColor", "ec" },
    { "emission", "e" }, { "opacity", "op" }, { "normalCamera", "n" }, { "bumpInterp", "bi" }, { "bumpValue", "bv" },
    { "eccentricity", "ec" }, { "cosinePower", "cp" }, { "diffuse", "dc" }, { "reflectivity", "rfl" }, { "repeatUV", "re" },
    { "offset", "o" }, { "wrapU", "wu" }, { "wrapV", "wv" }, { "colorSpace", "cs" }, { "outUV", "o" },
    { "input", "ip" }, { "inputPolymesh", "ip" }
};

}

/*-------------------------------------------------------------------------*/

CMayaPlug::CMayaPlug( void )
    : m_node()
    , m_key()
    , m_hasIndex( false )
    , m_first( 0 )
    , m_last( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaPlug::~CMayaPlug()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CMayaPlug::GetNodeName( void ) const {GUCEF_TRACE; return m_node; }
const CORE::CString& CMayaPlug::GetKey( void ) const {GUCEF_TRACE; return m_key; }
bool CMayaPlug::HasIndex( void ) const {GUCEF_TRACE; return m_hasIndex; }
UInt32 CMayaPlug::GetFirstIndex( void ) const {GUCEF_TRACE; return m_first; }
UInt32 CMayaPlug::GetLastIndex( void ) const {GUCEF_TRACE; return m_last; }
UInt32 CMayaPlug::GetElementCount( void ) const {GUCEF_TRACE; return m_hasIndex ? m_last - m_first + 1 : 1; }

/*-------------------------------------------------------------------------*/

CORE::CString
CMayaPlug::ToShortName( const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<sizeof( Aliases ) / sizeof( Aliases[ 0 ] ); ++a )
        if ( name == Aliases[ a ][ 0 ] )
            return Aliases[ a ][ 1 ];
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CMayaPlug::Parse( const CORE::CString& text, bool requireNode )
{GUCEF_TRACE;

    m_node.Clear();
    m_key.Clear();
    m_hasIndex = false;
    m_first = m_last = 0;

    const char* chars = text.C_String();
    const size_t length = GUCEF_NULL != chars ? strlen( chars ) : 0;
    // the node part ends at the first dot; a name of a node never holds one
    size_t position = 0;
    while ( position < length && '.' != chars[ position ] )
        ++position;
    if ( position > 0 )
        m_node = CORE::CString( chars, (UInt32) position );
    if ( requireNode && m_node.IsNULLOrEmpty() )
        return false;
    if ( position >= length )
        return !requireNode || !m_node.IsNULLOrEmpty();
    ++position;

    // the segments: a name and an optional index or range
    while ( position < length )
    {
        size_t nameEnd = position;
        while ( nameEnd < length && '.' != chars[ nameEnd ] && '[' != chars[ nameEnd ] )
            ++nameEnd;
        const CORE::CString segment = ToShortName( CORE::CString( chars + position, (UInt32) ( nameEnd - position ) ) );
        position = nameEnd;
        bool indexed = false;
        UInt32 first = 0;
        UInt32 last = 0;
        if ( position < length && '[' == chars[ position ] )
        {
            const char* close = strchr( chars + position, ']' );
            if ( GUCEF_NULL == close )
                return false;
            const CORE::CString inside( chars + position + 1, (UInt32) ( close - chars - position - 1 ) );
            const char* colon = strchr( inside.C_String(), ':' );
            if ( inside.IsNULLOrEmpty() )
                return false;
            first = (UInt32) strtoul( inside.C_String(), GUCEF_NULL, 10 );
            last = GUCEF_NULL != colon ? (UInt32) strtoul( colon + 1, GUCEF_NULL, 10 ) : first;
            if ( last < first )
                return false;
            indexed = true;
            position = (size_t) ( close - chars ) + 1;
        }
        const bool isLast = position >= length;
        if ( !m_key.IsNULLOrEmpty() )
            m_key += ".";
        m_key += segment;
        if ( indexed )
        {
            if ( isLast )
            {
                m_hasIndex = true;
                m_first = first;
                m_last = last;
            }
            else
            {
                m_key += "[" + CORE::UInt32ToString( first ) + "]";
            }
        }
        if ( position < length )
        {
            if ( '.' != chars[ position ] )
                return false;
            ++position;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
