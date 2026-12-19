/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreLog.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Directs the log of OgreNext to the GUCEF logs.
 *
 *  The adapter makes the default log of OgreNext without a log file and with no output of its own, before the
 *  OgreNext Root is made, so the messages of the start up of Root are caught too. The messages are mapped by
 *  COgreLogLevelMapper: trivial and normal messages go to the system log, critical messages to the error log, all
 *  with the prefix "OgreNext: ". OgreNext has no warning level.
 *
 *  When an OgreNext log manager exists already when the adapter is made, the adapter adds its log to that manager and
 *  leaves the manager to its owner.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLogAdapter : public Ogre::LogListener
{
    public:

    COgreNextLogAdapter( void );

    virtual ~COgreNextLogAdapter() GUCEF_VIRTUAL_OVERRIDE;

    virtual void messageLogged( const Ogre::String& message ,
                                Ogre::LogMessageLevel lml   ,
                                bool maskDebug              ,
                                const Ogre::String& logName ,
                                bool& skipThisMessage       ) GUCEF_VIRTUAL_OVERRIDE;

    /** The Ogre log that the adapter listens to */
    Ogre::Log* GetLog( void ) const;

    private:

    COgreNextLogAdapter( const COgreNextLogAdapter& src );              /**< not implemented */
    COgreNextLogAdapter& operator=( const COgreNextLogAdapter& src );   /**< not implemented */

    private:

    Ogre::LogManager* m_logManager;
    bool m_ownsLogManager;
    Ogre::Log* m_log;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H ? */
