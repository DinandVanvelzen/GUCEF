/*
 *  pluginglueOGRE: The cooked form of a level sequence (.gupseq)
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H
#include "pluginglueOGRE_CLevelSequenceDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H ? */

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
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CLevelSequenceDefinition::FormatName = "gupseq";
const UInt32 CLevelSequenceDefinition::FormatVersion;
const char* const CLevelSequenceDefinition::FileExtension = "gupseq";

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SKey::SKey( void )
    : time( 0.0f )
    , value( 0.0f )
    , inTangent( 0.0f )
    , outTangent( 0.0f )
    , interpolation( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SPropertyTrack::SPropertyTrack( void )
    : node()
    , property()
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SCameraCut::SCameraCut( void )
    : time( 0.0f )
    , camera()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SEvent::SEvent( void )
    : time( 0.0f )
    , endTime( 0.0f )
    , name()
    , node()
    , forwards( true )
    , backwards( false )
    , payload( "payload", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SAudio::SAudio( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , node()
    , effect()
    , volume()
    , pitch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SClip::SClip( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , playRate( 1.0f )
    , reverse( false )
    , node()
    , clip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SSubSequence::SSubSequence( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , timeScale( 1.0f )
    , file()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::CLevelSequenceDefinition( void )
    : CORE::CIDataNodeSerializable()
    , name()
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
    , animations()
    , cameraCuts()
    , properties()
    , events()
    , audio()
    , clips()
    , subSequences()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::IsEmpty( void ) const
{GUCEF_TRACE;

    return animations.empty() && cameraCuts.empty() && properties.empty() && events.empty() && audio.empty() && clips.empty() && subSequences.empty();
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CLevelSequenceDefinition::Serialize: not implemented yet (WS22k1)" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                       const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CLevelSequenceDefinition::Deserialize: not implemented yet (WS22k1)" );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLevelSequenceDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLevelSequenceDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLevelSequenceDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRE::CLevelSequenceDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Load( const CORE::CString& vfsPath, CLevelSequenceDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CLevelSequenceDefinition::Load: not implemented yet (WS22k1)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Save( const CORE::CString& vfsPath, const CLevelSequenceDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CLevelSequenceDefinition::Save: not implemented yet (WS22k1)";
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
