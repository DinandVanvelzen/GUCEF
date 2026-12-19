/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRENEXTENTRYSCOPE_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRENEXTENTRYSCOPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "OgreNextSupportEntries.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Holds the line lock of OgreNext for as long as it lives, as a COgreNextLineLockScope or as a COgreNextRenderContextScope of the module */
class COgreNextEntryScope
{
    public:

    /** The way the lock is taken */
    enum EKind
    {
        KIND_LINELOCKSCOPE      = 0 ,
        KIND_RENDERCONTEXTSCOPE     = 1
    };

    COgreNextEntryScope( const COgreNextSupportEntries& scopes, EKind kind );

    ~COgreNextEntryScope();

    private:

    COgreNextEntryScope( const COgreNextEntryScope& src );                /**< not implemented */
    COgreNextEntryScope& operator=( const COgreNextEntryScope& src );     /**< not implemented */

    private:

    const COgreNextSupportEntries& m_scopes;
    EKind m_kind;
    void* m_storage[ 16 ];  /**< room for the object of the module, which holds one scoped mutex */
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRENEXTENTRYSCOPE_H ? */
