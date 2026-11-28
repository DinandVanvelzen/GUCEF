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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CContentHeroImage.h"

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

CContentHeroImage::CContentHeroImage( void )
    : CORE::CIDataNodeSerializable()
    , m_path()
    , m_aspectWidth( 16 )
    , m_aspectHeight( 9 )
    , m_focalX( 500 )
    , m_focalY( 500 )
    , m_safeX( 0 )
    , m_safeY( 0 )
    , m_safeWidth( 0 )
    , m_safeHeight( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentHeroImage::CContentHeroImage( const CContentHeroImage& src )
    : CORE::CIDataNodeSerializable( src )
    , m_path( src.m_path )
    , m_aspectWidth( src.m_aspectWidth )
    , m_aspectHeight( src.m_aspectHeight )
    , m_focalX( src.m_focalX )
    , m_focalY( src.m_focalY )
    , m_safeX( src.m_safeX )
    , m_safeY( src.m_safeY )
    , m_safeWidth( src.m_safeWidth )
    , m_safeHeight( src.m_safeHeight )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentHeroImage::~CContentHeroImage()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentHeroImage&
CContentHeroImage::operator=( const CContentHeroImage& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_path = src.m_path;
        m_aspectWidth = src.m_aspectWidth;
        m_aspectHeight = src.m_aspectHeight;
        m_focalX = src.m_focalX;
        m_focalY = src.m_focalY;
        m_safeX = src.m_safeX;
        m_safeY = src.m_safeY;
        m_safeWidth = src.m_safeWidth;
        m_safeHeight = src.m_safeHeight;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CContentHeroImage::operator==( const CContentHeroImage& other ) const
{GUCEF_TRACE;

    return m_path == other.m_path &&
           m_aspectWidth == other.m_aspectWidth &&
           m_aspectHeight == other.m_aspectHeight &&
           m_focalX == other.m_focalX &&
           m_focalY == other.m_focalY &&
           m_safeX == other.m_safeX &&
           m_safeY == other.m_safeY &&
           m_safeWidth == other.m_safeWidth &&
           m_safeHeight == other.m_safeHeight;
}

/*-------------------------------------------------------------------------*/

bool
CContentHeroImage::operator!=( const CContentHeroImage& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetPath( const CORE::CString& value )
{GUCEF_TRACE;

    m_path = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentHeroImage::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetAspectWidth( UInt32 value )
{GUCEF_TRACE;

    m_aspectWidth = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetAspectWidth( void ) const
{GUCEF_TRACE;

    return m_aspectWidth;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetAspectHeight( UInt32 value )
{GUCEF_TRACE;

    m_aspectHeight = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetAspectHeight( void ) const
{GUCEF_TRACE;

    return m_aspectHeight;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetFocalX( UInt32 value )
{GUCEF_TRACE;

    m_focalX = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetFocalX( void ) const
{GUCEF_TRACE;

    return m_focalX;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetFocalY( UInt32 value )
{GUCEF_TRACE;

    m_focalY = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetFocalY( void ) const
{GUCEF_TRACE;

    return m_focalY;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetSafeX( UInt32 value )
{GUCEF_TRACE;

    m_safeX = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetSafeX( void ) const
{GUCEF_TRACE;

    return m_safeX;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetSafeY( UInt32 value )
{GUCEF_TRACE;

    m_safeY = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetSafeY( void ) const
{GUCEF_TRACE;

    return m_safeY;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetSafeWidth( UInt32 value )
{GUCEF_TRACE;

    m_safeWidth = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetSafeWidth( void ) const
{GUCEF_TRACE;

    return m_safeWidth;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::SetSafeHeight( UInt32 value )
{GUCEF_TRACE;

    m_safeHeight = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentHeroImage::GetSafeHeight( void ) const
{GUCEF_TRACE;

    return m_safeHeight;
}

/*-------------------------------------------------------------------------*/

Float64
CContentHeroImage::GetAspect( void ) const
{GUCEF_TRACE;

    if ( 0 == m_aspectWidth || 0 == m_aspectHeight )
        return 0.0;
    return (Float64) m_aspectWidth / (Float64) m_aspectHeight;
}

/*-------------------------------------------------------------------------*/

Float64
CContentHeroImage::GetAspectDistance( UInt32 width, UInt32 height ) const
{GUCEF_TRACE;

    const Float64 mine = GetAspect();
    if ( 0.0 == mine || 0 == width || 0 == height )
        return 1.0e9;
    const Float64 theirs = (Float64) width / (Float64) height;
    const Float64 larger = mine > theirs ? mine : theirs;
    const Float64 difference = mine > theirs ? mine - theirs : theirs - mine;
    return difference / larger;
}

/*-------------------------------------------------------------------------*/

bool
CContentHeroImage::HasSafeArea( void ) const
{GUCEF_TRACE;

    return m_safeWidth > 0 && m_safeHeight > 0;
}

/*-------------------------------------------------------------------------*/

void
CContentHeroImage::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsRelativePath( m_path, false ) )
        CProductDocumentRules::AddProblem( problems, where, "the hero image path \"" + m_path + "\" is not a relative path" );
    if ( 0 == m_aspectWidth || 0 == m_aspectHeight || m_aspectWidth > 1000 || m_aspectHeight > 1000 )
        CProductDocumentRules::AddProblem( problems, where, "the aspect ratio of \"" + m_path + "\" is not two numbers from 1 to 1000" );
    if ( m_focalX > 1000 || m_focalY > 1000 )
        CProductDocumentRules::AddProblem( problems, where, "the focal point of \"" + m_path + "\" is outside the image" );
    if ( m_safeX > 1000 || m_safeY > 1000 || m_safeWidth > 1000 || m_safeHeight > 1000 || m_safeX + m_safeWidth > 1000 || m_safeY + m_safeHeight > 1000 )
        CProductDocumentRules::AddProblem( problems, where, "the safe area of \"" + m_path + "\" is outside the image" );
}

/*-------------------------------------------------------------------------*/

bool
CContentHeroImage::Serialize( CORE::CDataNode& domRootNode                        ,
                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_path.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "path", m_path );
    domRootNode.SetAttribute( "aspectWidth", m_aspectWidth );
    domRootNode.SetAttribute( "aspectHeight", m_aspectHeight );
    domRootNode.SetAttribute( "focalX", m_focalX );
    domRootNode.SetAttribute( "focalY", m_focalY );
    domRootNode.SetAttribute( "safeX", m_safeX );
    domRootNode.SetAttribute( "safeY", m_safeY );
    domRootNode.SetAttribute( "safeWidth", m_safeWidth );
    domRootNode.SetAttribute( "safeHeight", m_safeHeight );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentHeroImage::Deserialize( const CORE::CDataNode& domRootNode                  ,
                     const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CContentHeroImage value;
    value.m_path = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "path" );
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "aspectWidth", 16, 0xFFFFFFFFu, value.m_aspectWidth ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "aspectHeight", 9, 0xFFFFFFFFu, value.m_aspectHeight ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "focalX", 500, 0xFFFFFFFFu, value.m_focalX ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "focalY", 500, 0xFFFFFFFFu, value.m_focalY ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "safeX", 0, 0xFFFFFFFFu, value.m_safeX ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "safeY", 0, 0xFFFFFFFFu, value.m_safeY ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "safeWidth", 0, 0xFFFFFFFFu, value.m_safeWidth ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "safeHeight", 0, 0xFFFFFFFFu, value.m_safeHeight ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CContentHeroImage::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CContentHeroImage( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentHeroImage::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CContentHeroImage";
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
