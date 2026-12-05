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

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#define GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H
#include "gucefGUPPACK_IGupPackUpdateObserver.h"
#define GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H
#endif /* GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H ? */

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
 *  The settings of the block level updater and of the compaction: how files are reached, what is trusted, and who is told
 *  about the progress. A class with private members: the defaults are those of the constructor.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackUpdateSettings
{
    public:

    CGupPackUpdateSettings( void );

    ~CGupPackUpdateSettings();

    /** the files of the packs and the directories; the native file access when it is a NULL pointer */
    const TGupPackFileAccessPtr& GetFileAccess( void ) const;
    void SetFileAccess( const TGupPackFileAccessPtr& value );

    /** what the packs that are read are accepted under: the trust anchors, the profile and the content keys of the key provider */
    const CGupPackTrustPolicy& GetPolicy( void ) const;
    void SetPolicy( const CGupPackTrustPolicy& value );

    /** digest and verify on the workers of the library */
    bool GetUseWorkers( void ) const;
    void SetUseWorkers( bool value );

    /** told about the progress and the steps of the journal; it can cancel. Not owned */
    IGupPackUpdateObserver* GetObserver( void ) const;
    void SetObserver( IGupPackUpdateObserver* value );

    private:

    TGupPackFileAccessPtr m_fileAccess;
    CGupPackTrustPolicy m_policy;
    bool m_useWorkers;
    IGupPackUpdateObserver* m_observer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H ? */
