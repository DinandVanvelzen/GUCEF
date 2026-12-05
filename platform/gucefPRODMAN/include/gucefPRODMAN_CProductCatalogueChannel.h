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

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUECHANNEL_H
#define GUCEF_PRODMAN_CPRODUCTCATALOGUECHANNEL_H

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
 *  A release channel of a product in the catalogue (live, beta, ptr, or any named channel): the name that the channel
 *  pointer of gucefPATCHER carries, a label to show, and where the pointer of the channel is in a release repository.
 *  Without an explicit pointer path the pointer is where PATCHER::CRepositoryLayout::GetPointerPath() puts it:
 *  "<product>/channels/<channel>.json".
 *
 *  The configuration form: { "name": "live", "label": "Live", "pointer": "mygame/channels/live.json", "default": true }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductCatalogueChannel : public CORE::CIDataNodeSerializable
{
    public:

    CProductCatalogueChannel( void );

    CProductCatalogueChannel( const CORE::CString& name, const CORE::CString& label = CORE::CString::Empty, bool isDefault = false );

    CProductCatalogueChannel( const CProductCatalogueChannel& src );

    virtual ~CProductCatalogueChannel();

    CProductCatalogueChannel& operator=( const CProductCatalogueChannel& src );

    bool operator==( const CProductCatalogueChannel& other ) const;

    /** The channel name, an identifier; it is what a channel pointer of gucefPATCHER carries */
    void SetName( const CORE::CString& name );

    const CORE::CString& GetName( void ) const;

    /** The text a person sees; the name when empty */
    void SetLabel( const CORE::CString& label );

    const CORE::CString& GetLabel( void ) const;

    CORE::CString GetDisplayLabel( void ) const;

    /** The path of the pointer of the channel in a release repository, relative to it; empty for the default place */
    void SetPointerPath( const CORE::CString& pointerPath );

    const CORE::CString& GetPointerPath( void ) const;

    /** The path of the pointer for the product: the explicit path, else the one of the repository layout; false for a name that makes no path */
    bool ResolvePointerPath( const CORE::CString& product, CORE::CString& path ) const;

    /** The channel a player gets when none is chosen; at most one channel of a product has it */
    void SetDefault( bool isDefault );

    bool IsDefault( void ) const;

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
    CORE::CString m_label;
    CORE::CString m_pointerPath;
    bool m_isDefault;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUECHANNEL_H ? */
