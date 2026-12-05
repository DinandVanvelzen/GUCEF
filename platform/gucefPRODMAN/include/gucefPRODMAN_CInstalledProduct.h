/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#define GUCEF_PRODMAN_CINSTALLEDPRODUCT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the registry of installed products (CInstalledProducts) holds of one product: where it is installed, from which channel, which release is installed, who owns the files (a store or the launcher),
 *  when it was last checked, the state it was in and the last error. Plain data, kept as JSON in the appdata mount.
 *
 *  The configuration form: { "productId": "mygame", "installRoot": "installs/mygame", "nativePath": "/home/p/Games/mygame", "channel": "live", "installedSequence": "12", "installedVersion": "1.4.0",
 *    "storeId": "direct", "storeApplicationId": "", "storeManaged": false, "contentRoot": "", "lastCheckUtc": "1767225600000", "state": "ready", "lastError": "", "updatePolicy": "manual", "paused": false }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CInstalledProduct : public CORE::CIDataNodeSerializable
{
    public:

    CInstalledProduct( void );

    CInstalledProduct( const CInstalledProduct& src );

    virtual ~CInstalledProduct();

    CInstalledProduct& operator=( const CInstalledProduct& src );

    bool operator==( const CInstalledProduct& other ) const;

    bool operator!=( const CInstalledProduct& other ) const;

    /** The product of the catalogue */
    void SetProductId( const CORE::CString& value );

    const CORE::CString& GetProductId( void ) const;

    /** The VFS path of the install mount: the root of the install state (".patch/state.json") and, in the side by side layout, of "current" */
    void SetInstallRoot( const CORE::CString& value );

    const CORE::CString& GetInstallRoot( void ) const;

    /** The directory of the file system the install root is mounted from, so the mount can be made again after a restart; empty when the application mounts the root itself */
    void SetNativePath( const CORE::CString& value );

    const CORE::CString& GetNativePath( void ) const;

    /** The channel the install follows */
    void SetChannel( const CORE::CString& value );

    const CORE::CString& GetChannel( void ) const;

    /** The sequence of the installed release, 0 when nothing is installed */
    void SetInstalledSequence( UInt64 value );

    UInt64 GetInstalledSequence( void ) const;

    /** The version text of the installed release */
    void SetInstalledVersion( const CORE::CString& value );

    const CORE::CString& GetInstalledVersion( void ) const;

    /** The store integration that owns the install: "direct", or the id of a store provider; empty when not detected yet */
    void SetStoreId( const CORE::CString& value );

    const CORE::CString& GetStoreId( void ) const;

    /** The identity of the product in that store */
    void SetStoreApplicationId( const CORE::CString& value );

    const CORE::CString& GetStoreApplicationId( void ) const;

    /** The store owns the install: store-owned components are never written and the launcher-owned ones are patched into the content root */
    void SetStoreManaged( bool value );

    bool GetStoreManaged( void ) const;

    /** The VFS path of the content root of a store-managed install, where the launcher-owned components are installed; empty for an install that is not store-managed */
    void SetContentRoot( const CORE::CString& value );

    const CORE::CString& GetContentRoot( void ) const;

    /** When the install was last checked against its sources, milliseconds since 1970 UTC, 0 for never */
    void SetLastCheckUtc( UInt64 value );

    UInt64 GetLastCheckUtc( void ) const;

    /** The state name the product was in (see CProductStatus::StateToString()), what is shown while no check has been made yet */
    void SetState( const CORE::CString& value );

    const CORE::CString& GetState( void ) const;

    /** The reason of the latest failure; empty after a success */
    void SetLastError( const CORE::CString& value );

    const CORE::CString& GetLastError( void ) const;

    /** "automatic" (update when found), "download-only" (prepare, apply on request) or "manual" */
    void SetUpdatePolicy( const CORE::CString& value );

    const CORE::CString& GetUpdatePolicy( void ) const;

    /** The player paused the product: nothing is started for it until it is resumed */
    void SetPaused( bool value );

    bool GetPaused( void ) const;

    /** Whether a release is installed */
    bool IsInstalled( void ) const;

    /** The VFS path the files of the product are read from: the content root of a store-managed install, else the install root */
    const CORE::CString& GetEffectiveRoot( void ) const;

    static bool IsValidUpdatePolicy( const CORE::CString& policy );

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_productId;
    CORE::CString m_installRoot;
    CORE::CString m_nativePath;
    CORE::CString m_channel;
    UInt64 m_installedSequence;
    CORE::CString m_installedVersion;
    CORE::CString m_storeId;
    CORE::CString m_storeApplicationId;
    bool m_storeManaged;
    CORE::CString m_contentRoot;
    UInt64 m_lastCheckUtc;
    CORE::CString m_state;
    CORE::CString m_lastError;
    CORE::CString m_updatePolicy;
    bool m_paused;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCT_H ? */
