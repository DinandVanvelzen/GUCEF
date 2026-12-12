/*
 *  AssetConverterLib: A sequence of a scene: property tracks, camera cuts, events, audio, clips and sub sequences over time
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

#ifndef ASSETCONVERTERLIB_CASSETSEQUENCE_H
#include "AssetConverterLib_CAssetSequence.h"
#define ASSETCONVERTERLIB_CASSETSEQUENCE_H
#endif /* ASSETCONVERTERLIB_CASSETSEQUENCE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

CAssetSequence::SKey::SKey( void )
    : time( 0.0f )
    , value( 0.0f )
    , inTangent( 0.0f )
    , outTangent( 0.0f )
    , interpolation( INTERPOLATION_LINEAR )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SPropertyTrack::SPropertyTrack( void )
    : node( -1 )
    , property()
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SCameraCut::SCameraCut( void )
    : time( 0.0f )
    , cameraNode( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SEvent::SEvent( void )
    : time( 0.0f )
    , endTime( 0.0f )
    , name()
    , payload( "payload", GUCEF_DATATYPE_OBJECT )
    , node( -1 )
    , forwards( true )
    , backwards( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SAudio::SAudio( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , node( -1 )
    , audioEffect( -1 )
    , volume()
    , pitch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SClip::SClip( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , playRate( 1.0f )
    , reverse( false )
    , node( -1 )
    , clip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SSubSequence::SSubSequence( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , timeScale( 1.0f )
    , sequence( -1 )
    , source()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::CAssetSequence( void )
    : name()
    , node( -1 )
    , animation( -1 )
    , start( 0.0f )
    , end( 0.0f )
    , frameRate( 30.0f )
    , autoPlay( false )
    , loopCount( 0 )
    , playRate( 1.0f )
    , startTime( 0.0f )
    , randomStartTime( false )
    , restoreState( false )
    , disableCameraCuts( false )
    , pauseAtEnd( false )
    , properties()
    , cameraCuts()
    , events()
    , audio()
    , clips()
    , subSequences()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::RemapNodes( const GUCEF::vector< Int32 >& oldToNew )
{GUCEF_TRACE;

    (void) oldToNew;
}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    (void) scale;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::Serialize( CORE::CDataNode& dataNode ) const
{GUCEF_TRACE;

    (void) dataNode;
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CAssetSequence::Serialize: not implemented yet (WS22g)" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::Deserialize( const CORE::CDataNode& dataNode )
{GUCEF_TRACE;

    (void) dataNode;
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CAssetSequence::Deserialize: not implemented yet (WS22g)" );
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
