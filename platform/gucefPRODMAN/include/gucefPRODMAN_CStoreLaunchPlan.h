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

#ifndef GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#define GUCEF_PRODMAN_CSTORELAUNCHPLAN_H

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
 *  How a product is started in the world of a store (CIStoreIntegration::GetLaunchPlan()): DIRECT is the launch plan of the catalogue as a process (what CProductLauncher does), STORE_URI hands a URI
 *  to the system so the store client starts the product (the overlay and its checks are then the store's), CHILD_PROCESS starts the product as a child process of the program the store started and passes
 *  the arguments and environment of the store through unchanged. The plan names what is passed; starting is the job of the caller.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStoreLaunchPlan : public CORE::CIDataNodeSerializable
{
    public:

    CStoreLaunchPlan( void );

    CStoreLaunchPlan( const CStoreLaunchPlan& src );

    virtual ~CStoreLaunchPlan();

    CStoreLaunchPlan& operator=( const CStoreLaunchPlan& src );

    bool operator==( const CStoreLaunchPlan& other ) const;

    bool operator!=( const CStoreLaunchPlan& other ) const;

    /** One of KindDirect, KindStoreUri and KindChildProcess */
    void SetKind( const CORE::CString& value );

    const CORE::CString& GetKind( void ) const;

    /** KindStoreUri: the URI to open with the system */
    void SetUri( const CORE::CString& value );

    const CORE::CString& GetUri( void ) const;

    /** KindChildProcess: the arguments of the program the store started, for the product */
    void SetArguments( const CORE::CString::StringVector& value );

    const CORE::CString::StringVector& GetArguments( void ) const;

    /** KindChildProcess: the environment variables to set for the product */
    void SetEnvironment( const CORE::CString::StringMap& value );

    const CORE::CString::StringMap& GetEnvironment( void ) const;

    /** Why this plan, for the log and the display */
    void SetDetail( const CORE::CString& value );

    const CORE::CString& GetDetail( void ) const;

    static const CORE::CString KindDirect;          /**< "direct" */
    static const CORE::CString KindStoreUri;        /**< "store-uri" */
    static const CORE::CString KindChildProcess;    /**< "child-process" */

    bool IsDirect( void ) const;

    bool IsStoreUri( void ) const;

    bool IsChildProcess( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_kind;
    CORE::CString m_uri;
    CORE::CString::StringVector m_arguments;
    CORE::CString::StringMap m_environment;
    CORE::CString m_detail;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSTORELAUNCHPLAN_H ? */
