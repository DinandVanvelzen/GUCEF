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

#ifndef GUCEF_PRODMAN_CPRODUCTREQUIREMENTS_H
#define GUCEF_PRODMAN_CPRODUCTREQUIREMENTS_H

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
 *  What a product needs of the machine and of the programs that manage it: the platforms it is for ("linux", "windows", "macos", or with an architecture "linux-arm64"; none: every platform), the least version
 *  of the launcher and of the update service that can manage it.
 *
 *  The configuration form: { "platforms": [ "windows", "linux" ], "minimumLauncherVersion": "1.2", "minimumServiceVersion": "1.0" }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductRequirements : public CORE::CIDataNodeSerializable
{
    public:

    CProductRequirements( void );

    CProductRequirements( const CProductRequirements& src );

    virtual ~CProductRequirements();

    CProductRequirements& operator=( const CProductRequirements& src );

    bool operator==( const CProductRequirements& other ) const;

    bool operator!=( const CProductRequirements& other ) const;

    /** The platform keys the product is for; empty for every platform */
    void SetPlatforms( const CORE::CString::StringVector& value );

    const CORE::CString::StringVector& GetPlatforms( void ) const;

    /** A version of up to four numbers; empty for any */
    void SetMinimumLauncherVersion( const CORE::CString& value );

    const CORE::CString& GetMinimumLauncherVersion( void ) const;

    /** A version of up to four numbers; empty for any */
    void SetMinimumServiceVersion( const CORE::CString& value );

    const CORE::CString& GetMinimumServiceVersion( void ) const;

    /**
     *  Whether the product is for the platform: the platform list is empty, holds the platform, or holds the platform
     *  with the architecture ("linux-arm64" for platform "linux" and architecture "arm64"). Keys compare in lower case
     */
    bool IsPlatformSupported( const CORE::CString& platform, const CORE::CString& architecture ) const;

    /**
     *  Whether the machine and the programs meet the requirements. An empty program version is a program that does not
     *  say its version and meets any minimum
     *
     *  @param reason receives why not, empty when met
     */
    bool IsMetBy( const CORE::CString& platform, const CORE::CString& architecture, const CORE::CString& launcherVersion, const CORE::CString& serviceVersion, CORE::CString& reason ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString::StringVector m_platforms;
    CORE::CString m_minimumLauncherVersion;
    CORE::CString m_minimumServiceVersion;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTREQUIREMENTS_H ? */
