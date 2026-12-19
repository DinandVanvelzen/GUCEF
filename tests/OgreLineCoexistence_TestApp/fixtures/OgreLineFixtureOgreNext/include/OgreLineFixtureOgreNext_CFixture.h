/*
 *  OgreLineFixtureOgreNext: fixture plugin of the coexistence test, drives OgreNext without OgreNext types in its interface
 *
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

#ifndef OGRELINEFIXTUREOGRENEXT_CFIXTURE_H
#define OGRELINEFIXTUREOGRENEXT_CFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "IOgreLineFixture.h"
#include "OgreLineFixtureOgreNext_CWindowSlot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The fixture of OgreNext */
class CFixture : public IOgreLineFixture
{
    public:

    CFixture( void );

    virtual ~CFixture() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetLineName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StartLine( const CORE::CString& renderer, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void StopLine( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetRenderer( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 MakeWindow( UInt32 width, UInt32 height, const CORE::CString& platformBackend ) GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::TWindowContextPtr GetWindowContext( UInt32 windowId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CloseWindow( UInt32 windowId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ResizeWindow( UInt32 windowId, UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetClearColour( UInt32 windowId, UInt8 r, UInt8 g, UInt8 b ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetQuad( UInt32 windowId, Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeTexture( const CORE::CString& textureName, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DropTexture( const CORE::CString& textureName ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetTextureQuad( UInt32 windowId, const CORE::CString& textureName, Int32 x, Int32 y, UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RenderFrame( UInt32 windowId, COgreLineFixturePixels* pixels ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CFixture( const CFixture& src );                /**< not implemented */
    CFixture& operator=( const CFixture& src );     /**< not implemented */

    typedef GUCEF::map< UInt32, CWindowSlot* > TWindowMap;
    typedef GUCEF::map< CORE::CString, Ogre::TextureGpu* > TTextureMap;

    CWindowSlot* GetSlot( UInt32 windowId ) const;

    void DestroyTexture( Ogre::TextureGpu* texture );

    private:

    CORE::CString m_renderer;
    bool m_started;
    UInt32 m_lastWindowId;
    TWindowMap m_windows;
    TTextureMap m_textures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRENEXT */
}; /* namespace GUCEF */

#endif /* OGRELINEFIXTUREOGRENEXT_CFIXTURE_H ? */
