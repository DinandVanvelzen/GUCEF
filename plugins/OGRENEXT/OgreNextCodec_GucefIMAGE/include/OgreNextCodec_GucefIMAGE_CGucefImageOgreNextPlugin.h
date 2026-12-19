/*
 *  OgreNextCodec_GucefIMAGE: OgreNext plugin that decodes and encodes the image formats of gucefIMAGE for OgreNext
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

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTPLUGIN_H
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTPLUGIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePlugin.h"
#include "OgreStringVector.h"

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H
#include "OgreNextCodec_GucefIMAGE_macros.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGucefImageOgreNextCodec;

/*-------------------------------------------------------------------------*/

/**
 *  OgreNext plugin that gives OgreNext an image codec for every file extension that gucefIMAGE has a decoder or an
 *  encoder for, so OgreNext decodes the image formats that it has no codec for (BMP, TGA, ...) through gucefIMAGE.
 *
 *  The extensions are those of the image codec registry of gucefIMAGE and of the codecs of the family "ImageCodec" in
 *  the codec registry of gucefCORE. The formats that are uploaded to the GPU as they are (dds, ktx, pkm, astc, pvr)
 *  stay with the codecs of OgreNext, as does every extension that has an OgreNext codec already, whoever registered it.
 *
 *  The extensions are taken when the plugin is installed and again whenever gucefIMAGE gets a codec, for example
 *  because an image plugin is loaded later.
 */
class GUCEF_OGRENEXTCODEC_GUCEFIMAGE_EXPORT_CPP CGucefImageOgreNextPlugin : public Ogre::Plugin ,
                                                                     public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CGucefImageOgreNextPlugin >    TEventCallback;

    CGucefImageOgreNextPlugin( void );

    virtual ~CGucefImageOgreNextPlugin() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void install( const Ogre::NameValuePairList* options ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void initialise( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void shutdown( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void uninstall( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void getAbiCookie( Ogre::AbiCookie& outAbiCookie ) GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the OgreNext codecs match the codecs of gucefIMAGE now. Returns the number of OgreNext codecs this plugin has */
    UInt32 RefreshCodecs( void );

    /** The extensions this plugin has OgreNext codecs for */
    Ogre::StringVector GetExtensions( void ) const;

    private:

    CGucefImageOgreNextPlugin( const CGucefImageOgreNextPlugin& src );              /**< not implemented */
    CGucefImageOgreNextPlugin& operator=( const CGucefImageOgreNextPlugin& src );   /**< not implemented */

    void OnCodecRegistryChanged( CORE::CNotifier* notifier   ,
                                 const CORE::CEvent& eventId ,
                                 CORE::CICloneable* evenData );

    void SubscribeToCodecRegistries( void );

    private:

    typedef GUCEF::map< Ogre::String, CGucefImageOgreNextCodec* > TCodecMap;

    mutable MT::CMutex m_lock;
    TCodecMap m_codecs;
    bool m_installed;
    bool m_subscribedToRegistries;
    bool m_subscribedToFamily;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTPLUGIN_H ? */
