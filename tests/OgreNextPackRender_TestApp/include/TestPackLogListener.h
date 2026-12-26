/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef TESTPACKLOGLISTENER_H
#define TESTPACKLOGLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreLog.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Keeps the critical messages of OgreNext: textures, shaders and materials that cannot be loaded are reported there and not to the caller */
class CPackLogListener : public Ogre::LogListener
{
    public:

    CPackLogListener( void );

    virtual ~CPackLogListener() GUCEF_VIRTUAL_OVERRIDE;

    virtual void messageLogged( const Ogre::String& message, Ogre::LogMessageLevel lml, bool maskDebug, const Ogre::String& logName, bool& skipThisMessage ) GUCEF_VIRTUAL_OVERRIDE;

    /** The messages since the last call; textures are loaded on another thread */
    void Take( GUCEF::CORE::CString::StringVector& messages );

    private:

    CPackLogListener( const CPackLogListener& src );                /**< not implemented */
    CPackLogListener& operator=( const CPackLogListener& src );     /**< not implemented */

    GUCEF::MT::CMutex m_lock;
    GUCEF::CORE::CString::StringVector m_messages;
};

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKLOGLISTENER_H ? */
