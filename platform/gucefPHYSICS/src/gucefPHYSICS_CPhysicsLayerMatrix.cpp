/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPHYSICS_CPhysicsLayerMatrix.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsLayerMatrix::CPhysicsLayerMatrix( void )
{GUCEF_TRACE;

    SetAll( true );
}

/*-------------------------------------------------------------------------*/

CPhysicsLayerMatrix::CPhysicsLayerMatrix( const CPhysicsLayerMatrix& src )
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < MaxLayers; ++i )
    {
        m_rows[ i ] = src.m_rows[ i ];
        m_names[ i ] = src.m_names[ i ];
    }
}

/*-------------------------------------------------------------------------*/

CPhysicsLayerMatrix::~CPhysicsLayerMatrix()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsLayerMatrix&
CPhysicsLayerMatrix::operator=( const CPhysicsLayerMatrix& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        for ( UInt32 i = 0; i < MaxLayers; ++i )
        {
            m_rows[ i ] = src.m_rows[ i ];
            m_names[ i ] = src.m_names[ i ];
        }
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::operator==( const CPhysicsLayerMatrix& other ) const
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < MaxLayers; ++i )
    {
        if ( m_rows[ i ] != other.m_rows[ i ] || m_names[ i ] != other.m_names[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::operator!=( const CPhysicsLayerMatrix& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsLayerMatrix::SetAll( bool collides )
{GUCEF_TRACE;

    const UInt64 value = collides ? ~(UInt64) 0 : (UInt64) 0;
    for ( UInt32 i = 0; i < MaxLayers; ++i )
        m_rows[ i ] = value;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::SetCollides( UInt32 layerA, UInt32 layerB, bool collides )
{GUCEF_TRACE;

    if ( layerA >= MaxLayers || layerB >= MaxLayers )
        return false;

    const UInt64 bitB = (UInt64) 1 << layerB;
    const UInt64 bitA = (UInt64) 1 << layerA;
    if ( collides )
    {
        m_rows[ layerA ] |= bitB;
        m_rows[ layerB ] |= bitA;
    }
    else
    {
        m_rows[ layerA ] &= ~bitB;
        m_rows[ layerB ] &= ~bitA;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::Collides( UInt32 layerA, UInt32 layerB ) const
{
    if ( layerA >= MaxLayers || layerB >= MaxLayers )
        return false;
    return 0 != ( m_rows[ layerA ] & ( (UInt64) 1 << layerB ) );
}

/*-------------------------------------------------------------------------*/

UInt64
CPhysicsLayerMatrix::GetLayerMask( UInt32 layer ) const
{
    if ( layer >= MaxLayers )
        return 0;
    return m_rows[ layer ];
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::SetLayerMask( UInt32 layer, UInt64 mask )
{GUCEF_TRACE;

    if ( layer >= MaxLayers )
        return false;

    const UInt64 selfBit = (UInt64) 1 << layer;
    m_rows[ layer ] = mask;
    for ( UInt32 i = 0; i < MaxLayers; ++i )
    {
        if ( i == layer )
            continue;
        if ( 0 != ( mask & ( (UInt64) 1 << i ) ) )
            m_rows[ i ] |= selfBit;
        else
            m_rows[ i ] &= ~selfBit;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::SetLayerName( UInt32 layer, const CORE::CString& name )
{GUCEF_TRACE;

    if ( layer >= MaxLayers )
        return false;
    m_names[ layer ] = name;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhysicsLayerMatrix::GetLayerName( UInt32 layer ) const
{
    if ( layer >= MaxLayers )
        return CORE::CString::Empty;
    return m_names[ layer ];
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::FindLayerByName( const CORE::CString& name, UInt32& layerIndex ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return false;
    for ( UInt32 i = 0; i < MaxLayers; ++i )
    {
        if ( m_names[ i ] == name )
        {
            layerIndex = i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhysicsLayerMatrix::FormatMaskHex( UInt64 mask )
{
    static const char hexDigits[] = "0123456789abcdef";
    char buffer[ 19 ];
    buffer[ 0 ] = '0';
    buffer[ 1 ] = 'x';
    for ( UInt32 i = 0; i < 16; ++i )
    {
        const UInt32 shift = ( 15 - i ) * 4;
        buffer[ 2 + i ] = hexDigits[ ( mask >> shift ) & 0xFU ];
    }
    buffer[ 18 ] = '\0';
    return CORE::CString( buffer, 18 );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::ParseMaskHex( const CORE::CString& text, UInt64& outMask )
{
    const char* data = text.C_String();
    const UInt32 length = text.Length();
    if ( GUCEF_NULL == data || 0 == length )
        return false;

    UInt32 pos = 0;
    if ( length >= 2 && '0' == data[ 0 ] && ( 'x' == data[ 1 ] || 'X' == data[ 1 ] ) )
        pos = 2;

    if ( pos >= length || ( length - pos ) > 16 )
        return false;

    UInt64 value = 0;
    for ( ; pos < length; ++pos )
    {
        const char ch = data[ pos ];
        UInt64 nibble = 0;
        if ( ch >= '0' && ch <= '9' )
            nibble = static_cast< UInt64 >( ch - '0' );
        else if ( ch >= 'a' && ch <= 'f' )
            nibble = static_cast< UInt64 >( ch - 'a' + 10 );
        else if ( ch >= 'A' && ch <= 'F' )
            nibble = static_cast< UInt64 >( ch - 'A' + 10 );
        else
            return false;
        value = ( value << 4 ) | nibble;
    }

    outMask = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetName( "LayerMatrix" );
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );

    CORE::CDataNode* rowsNode = node.FindOrAddChild( "rows", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == rowsNode )
        return false;
    rowsNode->Clear();
    rowsNode->SetName( "rows" );
    rowsNode->SetNodeType( GUCEF_DATATYPE_ARRAY );

    for ( UInt32 i = 0; i < MaxLayers; ++i )
    {
        if ( GUCEF_NULL == rowsNode->AddValueAsChild( FormatMaskHex( m_rows[ i ] ) ) )
            return false;
    }

    CORE::CDataNode* namesNode = node.FindOrAddChild( "names", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == namesNode )
        return false;
    namesNode->Clear();
    namesNode->SetName( "names" );
    namesNode->SetNodeType( GUCEF_DATATYPE_OBJECT );

    for ( UInt32 i = 0; i < MaxLayers; ++i )
    {
        if ( !m_names[ i ].IsNULLOrEmpty() )
        {
            if ( !namesNode->SetAttribute( CORE::UInt32ToString( i ), m_names[ i ] ) )
                return false;
        }
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsLayerMatrix::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* rowsNode = node.FindChild( "rows" );
    if ( GUCEF_NULL == rowsNode )
        return false;

    CPhysicsLayerMatrix parsed;
    UInt32 rowIndex = 0;
    CORE::CDataNode::const_iterator it = rowsNode->ConstBegin();
    while ( it != rowsNode->ConstEnd() && rowIndex < MaxLayers )
    {
        const CORE::CDataNode* child = *it;
        if ( GUCEF_NULL == child || !child->HasValue() )
            return false;
        UInt64 mask = 0;
        if ( !ParseMaskHex( child->GetValue().AsString(), mask ) )
            return false;
        parsed.m_rows[ rowIndex ] = mask;
        ++rowIndex;
        ++it;
    }
    if ( rowIndex != MaxLayers || it != rowsNode->ConstEnd() )
        return false;

    /* Verify matrix symmetry */
    for ( UInt32 a = 0; a < MaxLayers; ++a )
    {
        for ( UInt32 b = a + 1; b < MaxLayers; ++b )
        {
            const bool ab = 0 != ( parsed.m_rows[ a ] & ( (UInt64) 1 << b ) );
            const bool ba = 0 != ( parsed.m_rows[ b ] & ( (UInt64) 1 << a ) );
            if ( ab != ba )
                return false;
        }
    }

    const CORE::CDataNode* namesNode = node.FindChild( "names" );
    if ( GUCEF_NULL != namesNode )
    {
        const UInt32 attCount = namesNode->GetAttCount();
        for ( UInt32 i = 0; i < attCount; ++i )
        {
            const CORE::CDataNode::TKeyValuePair* attr = namesNode->GetAttribute( i );
            if ( GUCEF_NULL == attr )
                continue;
            const char* keyData = attr->first.C_String();
            const UInt32 keyLen = attr->first.Length();
            if ( GUCEF_NULL == keyData || 0 == keyLen )
                return false;
            UInt64 parsedIndex = 0;
            for ( UInt32 k = 0; k < keyLen; ++k )
            {
                const char ch = keyData[ k ];
                if ( ch < '0' || ch > '9' )
                    return false;
                parsedIndex = ( parsedIndex * 10 ) + static_cast< UInt64 >( ch - '0' );
                if ( parsedIndex >= MaxLayers )
                    return false;
            }
            const UInt32 layerIndex = static_cast< UInt32 >( parsedIndex );
            parsed.m_names[ layerIndex ] = attr->second.AsString();
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
