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

#ifndef GUCEF_GUPPACK_CGUPPACKWORKGROUP_H
#define GUCEF_GUPPACK_CGUPPACKWORKGROUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKWORKITEM_H
#include "gucefGUPPACK_IGupPackWorkItem.h"
#define GUCEF_GUPPACK_IGUPPACKWORKITEM_H
#endif /* GUCEF_GUPPACK_IGUPPACKWORKITEM_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runs work items on the workers of the library and lets the submitter wait for all of them. When there are no
 *  workers, or their queue is full, the item is run by the submitter, so a group always finishes.
 *  The items stay owned by the caller and have to stay alive until Wait() has returned.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackWorkGroup
{
    public:

    CGupPackWorkGroup( void );
    ~CGupPackWorkGroup();

    /** hands the item to a worker, or runs it here */
    void Run( IGupPackWorkItem* item );

    /** returns when every item that was handed to the group has been run */
    void Wait( void );

    /** called by the worker that has run an item of the group */
    void ItemDone( void );

    private:

    CGupPackWorkGroup( const CGupPackWorkGroup& src );
    CGupPackWorkGroup& operator=( const CGupPackWorkGroup& src );

    private:

    MT::CTAtomic< Int32 > m_outstanding;
    MT::CSemaphore m_done;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKWORKGROUP_H ? */
