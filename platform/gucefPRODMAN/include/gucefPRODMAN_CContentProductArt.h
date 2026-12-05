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

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#include "gucefPRODMAN_CContentHeroImage.h"
#define GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#endif /* GUCEF_PRODMAN_CCONTENTHEROIMAGE_H ? */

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
 *  The art of one product in the content pack: hero images per aspect ratio (CContentHeroImage, with focal point and
 *  safe area), the logo, the icon and the accent colour that tints the controls while the product is shown. Paths are
 *  below the art mount.
 *
 *  The configuration form: { "productId": "mygame", "accentColour": "#3366CC", "logo": "mygame/logo.png", "icon": "mygame/icon.png",
 *  "heroes": [ { ... CContentHeroImage ... } ] }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CContentProductArt : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CContentProductArt > TVector;

    CContentProductArt( void );

    CContentProductArt( const CContentProductArt& src );

    virtual ~CContentProductArt();

    CContentProductArt& operator=( const CContentProductArt& src );

    bool operator==( const CContentProductArt& other ) const;

    void SetProductId( const CORE::CString& productId );

    const CORE::CString& GetProductId( void ) const;

    /** "#RRGGBB" or "#RRGGBBAA"; empty for the theme's own */
    void SetAccentColour( const CORE::CString& accentColour );

    const CORE::CString& GetAccentColour( void ) const;

    void SetLogoPath( const CORE::CString& logoPath );

    const CORE::CString& GetLogoPath( void ) const;

    void SetIconPath( const CORE::CString& iconPath );

    const CORE::CString& GetIconPath( void ) const;

    void SetHeroes( const CContentHeroImage::TVector& heroes );

    const CContentHeroImage::TVector& GetHeroes( void ) const;

    void AddHero( const CContentHeroImage& hero );

    /**
     *  The hero image whose aspect ratio is nearest to the one of the panel; false when the product has none. In the data
     *  saving mode the image of the nearest ratio is chosen all the same: the saving is in not fetching the images of the
     *  other ratios, which is the application's to do
     */
    bool FindNearestHero( UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero ) const;

    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_productId;
    CORE::CString m_accentColour;
    CORE::CString m_logoPath;
    CORE::CString m_iconPath;
    CContentHeroImage::TVector m_heroes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */
