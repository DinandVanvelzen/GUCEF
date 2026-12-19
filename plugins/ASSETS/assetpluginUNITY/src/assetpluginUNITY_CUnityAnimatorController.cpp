/*
 *  assetpluginUNITY: the data of a Unity AnimatorController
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

#include "assetpluginUNITY_CUnityAnimatorController.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityAnimatorController::SParameter::SParameter( void )
    : name()
    , type( PARAMETERTYPE_FLOAT )
    , defaultValue( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::SClip::SClip( void )
    : guid()
    , fileId( 0 )
    , path()
    , name()
    , humanoid( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorController::SClip::IsValid( void ) const
{GUCEF_TRACE;

    return !path.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CUnityAnimatorController::SClip::IsSame( const SClip& other ) const
{GUCEF_TRACE;

    return fileId == other.fileId && guid == other.guid;
}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::SBlendChild::SBlendChild( void )
    : clip()
    , threshold( 0.0f )
    , timeScale( 1.0f )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::SState::SState( void )
    : id()
    , speed( 1.0f )
    , speedParameterActive( false )
    , speedParameter()
    , ikOnFeet( false )
    , hasTree( false )
    , clip()
    , blendType( BLENDTYPE_SIMPLE1D )
    , blendParameter()
    , blendParameterY()
    , automaticThresholds( false )
    , minThreshold( 0.0f )
    , maxThreshold( 1.0f )
    , children()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::SCondition::SCondition( void )
    : mode( CONDITION_IF )
    , parameter()
    , threshold( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::STransition::STransition( void )
    : from( -1 )
    , to( -1 )
    , hasExitTime( false )
    , exitTime( 0.0f )
    , duration( 0.0f )
    , fixedDuration( true )
    , offset( 0.0f )
    , interruptionSource( 0 )
    , canTransitionToSelf( false )
    , conditions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::SLayer::SLayer( void )
    : name()
    , weight( 1.0f )
    , blendingMode( 0 )
    , entryState( -1 )
    , states()
    , transitions()
    , maskBones()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityAnimatorController::CUnityAnimatorController( void )
    : name()
    , parameters()
    , layers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CUnityAnimatorController::FindParameter( const CORE::CString& parameterName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<parameters.size(); ++i )
        if ( parameters[ i ].name == parameterName )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
