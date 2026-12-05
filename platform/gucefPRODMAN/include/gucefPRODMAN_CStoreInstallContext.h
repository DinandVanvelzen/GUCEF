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

#ifndef GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#define GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H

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
 *  What a store integration is given to recognise an install: where the install is (the VFS path of its mount and the directory of the file system underneath), the platform it runs on, and the command line
 *  arguments and environment variables of the program that manages the install (a store that started the launcher passes its marks there). The caller fills it; detection reads nothing from the process
 *  by itself, so a test or a service can describe any situation.
 *
 *  A secret that arrives in the arguments (an exchange code of a store's login) is never logged: providers handle it as a secret and the context is not written to logs.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStoreInstallContext : public CORE::CIDataNodeSerializable
{
    public:

    CStoreInstallContext( void );

    CStoreInstallContext( const CStoreInstallContext& src );

    virtual ~CStoreInstallContext();

    CStoreInstallContext& operator=( const CStoreInstallContext& src );

    bool operator==( const CStoreInstallContext& other ) const;

    bool operator!=( const CStoreInstallContext& other ) const;

    /** The VFS path of the install mount */
    void SetInstallRoot( const CORE::CString& value );

    const CORE::CString& GetInstallRoot( void ) const;

    /** The directory of the file system the install root is mounted from; empty when unknown */
    void SetNativeInstallRoot( const CORE::CString& value );

    const CORE::CString& GetNativeInstallRoot( void ) const;

    /** The platform key ("linux", "windows", "macos"); empty for the platform this code runs on */
    void SetPlatform( const CORE::CString& value );

    const CORE::CString& GetPlatform( void ) const;

    /** The architecture key ("x64", "arm64"); empty for the one this code runs on */
    void SetArchitecture( const CORE::CString& value );

    const CORE::CString& GetArchitecture( void ) const;

    /** The command line arguments of the program that manages the install */
    void SetArguments( const CORE::CString::StringVector& value );

    const CORE::CString::StringVector& GetArguments( void ) const;

    /** The environment variables of the program that manages the install */
    void SetEnvironment( const CORE::CString::StringMap& value );

    const CORE::CString::StringMap& GetEnvironment( void ) const;

    /** The value of the environment variable; false when it is not set */
    bool GetEnvironmentValue( const CORE::CString& name, CORE::CString& value ) const;

    /** Whether an argument is exactly the text */
    bool HasArgument( const CORE::CString& argument ) const;

    /** The text after the prefix of the first argument that starts with it ("-epicapp=" gives what follows the '='); false when none does */
    bool FindArgumentValue( const CORE::CString& prefix, CORE::CString& value ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_installRoot;
    CORE::CString m_nativeInstallRoot;
    CORE::CString m_platform;
    CORE::CString m_architecture;
    CORE::CString::StringVector m_arguments;
    CORE::CString::StringMap m_environment;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H ? */
