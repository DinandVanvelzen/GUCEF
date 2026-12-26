/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#include "AssetConverterLib_CTextureEncodeSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTextureEncodeSettings::CTextureEncodeSettings( void )
    : m_format()
    , m_container()
    , m_quality( 0.5f )
    , m_colourSpace( IMAGE::COLOURSPACE_SRGB )
    , m_content( IMAGE::IMAGECONTENT_COLOUR )
    , m_wrapMode( IMAGE::WRAPMODE_REPEAT )
    , m_generateMips( true )
    , m_isAlphaOpacity( false )
    , m_alphaCutoff( -1.0f )
    , m_isNormalInAlpha( false )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CORE::CString
CTextureEncodeSettings::GetKeyText( void ) const
{GUCEF_TRACE;

    return m_format + "|" + m_container + "|" + CORE::ToString( m_quality ) + "|" + CORE::UInt32ToString( (UInt32) m_colourSpace ) + "|" +
           CORE::UInt32ToString( (UInt32) m_content ) + "|" + CORE::UInt32ToString( (UInt32) m_wrapMode ) + ( m_generateMips ? "|mips" : "|one" ) +
           ( m_isNormalInAlpha ? "|normalag" : ( m_isAlphaOpacity ? "|opacity" : "|plain" ) ) + ( m_isAlphaOpacity && m_alphaCutoff >= 0.0f ? "|cut" + CORE::ToString( m_alphaCutoff ) : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
