/*
 *  AssetConverterLib: the executors of build steps by operation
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDFETCHSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildFetchStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDFETCHSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFETCHSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildConvertStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildCookStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDIMAGESTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildImageStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDIMAGESTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDIMAGESTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDTEXTURESTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildTextureStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDTEXTURESTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDTEXTURESTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDAUDIOSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildAudioStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDAUDIOSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDAUDIOSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDVIDEOSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildVideoStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDVIDEOSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDVIDEOSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOPYSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildCopyStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDCOPYSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCOPYSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREWRITESTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildRewriteStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDREWRITESTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREWRITESTEPEXECUTOR_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "AssetConverterLib_CPackBuildStepRegistry.h"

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

CPackBuildStepRegistry::CPackBuildStepRegistry( void )
    : m_lock()
    , m_executors()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildStepRegistry::~CPackBuildStepRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackBuildStepRegistry::RegisterBuiltIns( void )
{GUCEF_TRACE;

    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildFetchStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildConvertStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildCookStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildImageStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildTextureStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildAudioStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildVideoStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildCopyStepExecutor() ) );
    Register( TIPackBuildStepExecutorPtr( GUCEF_NEW CPackBuildRewriteStepExecutor() ) );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildStepRegistry::Register( const TIPackBuildStepExecutorPtr& executor )
{GUCEF_TRACE;

    if ( executor.IsNULL() )
        return;
    MT::CScopeMutex lock( m_lock );
    m_executors.push_back( executor );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStepRegistry::Unregister( const TIPackBuildStepExecutorPtr& executor )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( TPackBuildStepExecutorVector::iterator i = m_executors.begin(); i != m_executors.end(); ++i )
    {
        if ( (*i).GetPointer() == executor.GetPointer() )
        {
            m_executors.erase( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

TIPackBuildStepExecutorPtr
CPackBuildStepRegistry::Find( const CORE::CString& operation ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=m_executors.size(); i>0; --i )
        if ( m_executors[ i-1 ]->GetOperation() == operation )
            return m_executors[ i-1 ];
    return TIPackBuildStepExecutorPtr();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
