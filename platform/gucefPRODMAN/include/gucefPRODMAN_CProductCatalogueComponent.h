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

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUECOMPONENT_H
#define GUCEF_PRODMAN_CPRODUCTCATALOGUECOMPONENT_H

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
 *  A component of a product as the catalogue lists it, mirroring the component of the release manifest: a name, who owns its files and whether it is optional.
 *  The owner is "store" (a store installs and verifies the files and the engine never writes them on a store-managed install) or "launcher" (the engine's to install).
 *
 *  The configuration form: { "name": "base", "ownership": "store", "optional": false, "description": "The game" }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductCatalogueComponent : public CORE::CIDataNodeSerializable
{
    public:

    CProductCatalogueComponent( void );

    CProductCatalogueComponent( const CProductCatalogueComponent& src );

    virtual ~CProductCatalogueComponent();

    CProductCatalogueComponent& operator=( const CProductCatalogueComponent& src );

    bool operator==( const CProductCatalogueComponent& other ) const;

    bool operator!=( const CProductCatalogueComponent& other ) const;

    /** The component name, an identifier; the name the manifest uses */
    void SetName( const CORE::CString& value );

    const CORE::CString& GetName( void ) const;

    /** "store" or "launcher" (PATCHER::CReleaseComponent::OwnershipStore and OwnershipLauncher) */
    void SetOwnership( const CORE::CString& value );

    const CORE::CString& GetOwnership( void ) const;

    /** An optional component is installed only when selected */
    void SetOptional( bool value );

    bool GetOptional( void ) const;

    /** What a person reads about the component */
    void SetDescription( const CORE::CString& value );

    const CORE::CString& GetDescription( void ) const;

    /** Whether the store owns the files of the component */
    bool IsStoreOwned( void ) const;

    /** Whether the engine installs the files of the component */
    bool IsLauncherOwned( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_name;
    CORE::CString m_ownership;
    bool m_optional;
    CORE::CString m_description;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUECOMPONENT_H ? */
