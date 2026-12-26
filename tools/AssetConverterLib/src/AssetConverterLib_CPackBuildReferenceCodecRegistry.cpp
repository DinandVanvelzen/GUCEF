/*
 *  AssetConverterLib: the reference codecs by name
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDJSONREFERENCECODEC_H
#include "AssetConverterLib_CPackBuildJsonReferenceCodec.h"
#define ASSETCONVERTERLIB_CPACKBUILDJSONREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDJSONREFERENCECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDXMLREFERENCECODEC_H
#include "AssetConverterLib_CPackBuildXmlReferenceCodec.h"
#define ASSETCONVERTERLIB_CPACKBUILDXMLREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDXMLREFERENCECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCSVREFERENCECODEC_H
#include "AssetConverterLib_CPackBuildCsvReferenceCodec.h"
#define ASSETCONVERTERLIB_CPACKBUILDCSVREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCSVREFERENCECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDLINESREFERENCECODEC_H
#include "AssetConverterLib_CPackBuildLinesReferenceCodec.h"
#define ASSETCONVERTERLIB_CPACKBUILDLINESREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDLINESREFERENCECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDDRAWINGREFERENCECODEC_H
#include "AssetConverterLib_CPackBuildDrawingReferenceCodec.h"
#define ASSETCONVERTERLIB_CPACKBUILDDRAWINGREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDDRAWINGREFERENCECODEC_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "AssetConverterLib_CPackBuildReferenceCodecRegistry.h"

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

CPackBuildReferenceCodecRegistry::CPackBuildReferenceCodecRegistry( void )
    : m_lock()
    , m_codecs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceCodecRegistry::~CPackBuildReferenceCodecRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackBuildReferenceCodecRegistry::RegisterBuiltIns( void )
{GUCEF_TRACE;

    Register( TIPackBuildReferenceCodecPtr( GUCEF_NEW CPackBuildJsonReferenceCodec() ) );
    Register( TIPackBuildReferenceCodecPtr( GUCEF_NEW CPackBuildXmlReferenceCodec() ) );
    Register( TIPackBuildReferenceCodecPtr( GUCEF_NEW CPackBuildCsvReferenceCodec() ) );
    Register( TIPackBuildReferenceCodecPtr( GUCEF_NEW CPackBuildLinesReferenceCodec() ) );
    Register( TIPackBuildReferenceCodecPtr( GUCEF_NEW CPackBuildDrawingReferenceCodec() ) );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildReferenceCodecRegistry::Register( const TIPackBuildReferenceCodecPtr& codec )
{GUCEF_TRACE;

    if ( codec.IsNULL() )
        return;
    MT::CScopeMutex lock( m_lock );
    m_codecs.push_back( codec );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceCodecRegistry::Unregister( const TIPackBuildReferenceCodecPtr& codec )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( TPackBuildReferenceCodecVector::iterator i = m_codecs.begin(); i != m_codecs.end(); ++i )
    {
        if ( (*i).GetPointer() == codec.GetPointer() )
        {
            m_codecs.erase( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

TIPackBuildReferenceCodecPtr
CPackBuildReferenceCodecRegistry::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=m_codecs.size(); i>0; --i )
        if ( m_codecs[ i-1 ]->GetName() == name )
            return m_codecs[ i-1 ];
    return TIPackBuildReferenceCodecPtr();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
