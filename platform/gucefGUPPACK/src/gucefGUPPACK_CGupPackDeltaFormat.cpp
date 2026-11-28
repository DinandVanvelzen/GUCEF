/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include "gucefGUPPACK_CGupPackDeltaFormat.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackDeltaFormat::CGupPackDeltaFormat( void )
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


const char*
CGupPackDeltaFormat::Magic( void )
{GUCEF_TRACE;

    return "GUPDELTA";
}


/*-------------------------------------------------------------------------*/


const char*
CGupPackDeltaFormat::RootLabel( void )
{GUCEF_TRACE;

    static const char label[ 16 ] = { 'G','U','P','D','E','L','T','A','1','/','r','o','o','t','\0','\0' };
    return label;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackDeltaFormat::MakeSignatureInput( const UInt8* rootDigest32, UInt8* input )
{GUCEF_TRACE;

    memcpy( input, SignatureContext(), 14 );
    memcpy( input + 14, rootDigest32, 32 );
    return 46;
}

/*-------------------------------------------------------------------------*/

const char*
CGupPackDeltaFormat::SignatureContext( void )
{GUCEF_TRACE;

    static const char context[ 14 ] = { 'G','U','P','D','E','L','T','A','1','-','S','I','G','\0' };
    return context;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
