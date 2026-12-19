/*
 *  assetpluginABC: CAbcFaceSetReader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#include "assetpluginABC_CAbcFaceSetReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAbcFaceSetReader::CAbcFaceSetReader( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcFaceSetReader::~CAbcFaceSetReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcFaceSetReader::Read( const CAbcArchive& archive, UInt32 object, GUCEF::vector< UInt32 >& faces, UInt64& sampleCount, CORE::CString& error )
{GUCEF_TRACE;

    faces.clear();
    sampleCount = 0;
    CAbcCompound properties;
    CAbcCompound faceSet;
    if ( !archive.OpenProperties( object, properties, error ) || !properties.OpenChild( ".faceset", faceSet, error ) )
        return false;
    const Int32 index = faceSet.Find( ".faces" );
    GUCEF::vector< Float64 > numbers;
    if ( index < 0 || !faceSet.ReadNumbers( (UInt32) index, 0, numbers ) )
    {
        error = "The face set has no faces";
        return false;
    }
    sampleCount = faceSet.GetHeader( (UInt32) index ).GetSampleCount();
    for ( size_t n=0; n<numbers.size(); ++n )
        faces.push_back( numbers[ n ] < 0.0 ? 0xFFFFFFFFU : (UInt32) numbers[ n ] );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
