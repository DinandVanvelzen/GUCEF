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

#ifndef GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#define GUCEF_PRODMAN_CCONTENTHEROIMAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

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
 *  One hero image of a product in the content pack (gucefPRODMAN design section 5): the path below the art mount, the aspect ratio the image was made for, the focal point that stays visible whatever the
 *  window shape (the panel shows the image covering its area and keeps the focal point inside), and the safe area where the logo and text may be placed. Positions are in permille (0 to 1000) of the width and
 *  the height of the image, so no floating point text is read from a document; a safe area of width and height 0 means the image has none.
 *
 *  The configuration form: { "path": "mygame/hero-21x9.png", "aspectWidth": 21, "aspectHeight": 9, "focalX": 600, "focalY": 400,
 *    "safeX": 50, "safeY": 600, "safeWidth": 400, "safeHeight": 350 }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CContentHeroImage : public CORE::CIDataNodeSerializable
{
    public:

    CContentHeroImage( void );

    CContentHeroImage( const CContentHeroImage& src );

    virtual ~CContentHeroImage();

    CContentHeroImage& operator=( const CContentHeroImage& src );

    bool operator==( const CContentHeroImage& other ) const;

    bool operator!=( const CContentHeroImage& other ) const;

    /** The path of the image below the art mount */
    void SetPath( const CORE::CString& value );

    const CORE::CString& GetPath( void ) const;

    /** The width of the aspect ratio the image is made for */
    void SetAspectWidth( UInt32 value );

    UInt32 GetAspectWidth( void ) const;

    /** The height of the aspect ratio */
    void SetAspectHeight( UInt32 value );

    UInt32 GetAspectHeight( void ) const;

    /** Permille from the left of the point that has to stay visible */
    void SetFocalX( UInt32 value );

    UInt32 GetFocalX( void ) const;

    /** Permille from the top of the point that has to stay visible */
    void SetFocalY( UInt32 value );

    UInt32 GetFocalY( void ) const;

    /** Permille from the left of the safe area */
    void SetSafeX( UInt32 value );

    UInt32 GetSafeX( void ) const;

    /** Permille from the top of the safe area */
    void SetSafeY( UInt32 value );

    UInt32 GetSafeY( void ) const;

    /** Permille width of the safe area, 0 for none */
    void SetSafeWidth( UInt32 value );

    UInt32 GetSafeWidth( void ) const;

    /** Permille height of the safe area, 0 for none */
    void SetSafeHeight( UInt32 value );

    UInt32 GetSafeHeight( void ) const;

    typedef GUCEF::vector< CContentHeroImage > TVector;

    /** The width divided by the height of the aspect ratio; 0 when the ratio is not valid */
    Float64 GetAspect( void ) const;

    /** How far the aspect ratio of the image is from the one given, as the relative difference of the two ratios: 0 for equal */
    Float64 GetAspectDistance( UInt32 width, UInt32 height ) const;

    bool HasSafeArea( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_path;
    UInt32 m_aspectWidth;
    UInt32 m_aspectHeight;
    UInt32 m_focalX;
    UInt32 m_focalY;
    UInt32 m_safeX;
    UInt32 m_safeY;
    UInt32 m_safeWidth;
    UInt32 m_safeHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CCONTENTHEROIMAGE_H ? */
