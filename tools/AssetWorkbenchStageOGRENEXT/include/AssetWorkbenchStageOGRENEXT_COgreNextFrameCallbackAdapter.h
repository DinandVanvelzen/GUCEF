/*
 *  AssetWorkbenchStageOGRENEXT: the stage frame callback adapter of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTFRAMECALLBACKADAPTER_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTFRAMECALLBACKADAPTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreFrameListener.h>

#ifndef ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#define ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#endif /* ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Passes the start of a frame of the OgreNext Root on to a CIStageFrameCallback: the frame listener that stands for the
 *  callback while it is registered with the Root. It does not own the callback.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextFrameCallbackAdapter : public Ogre::FrameListener
{
    public:

    explicit COgreNextFrameCallbackAdapter( ASSETWORKBENCH::CIStageFrameCallback& callback );

    virtual ~COgreNextFrameCallbackAdapter() GUCEF_VIRTUAL_OVERRIDE;

    /** Tells the callback that a frame starts; the frame goes on */
    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    ASSETWORKBENCH::CIStageFrameCallback& GetCallback( void ) const;

    private:

    COgreNextFrameCallbackAdapter( const COgreNextFrameCallbackAdapter& src );
    COgreNextFrameCallbackAdapter& operator=( const COgreNextFrameCallbackAdapter& src );

    private:

    ASSETWORKBENCH::CIStageFrameCallback& m_callback;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTFRAMECALLBACKADAPTER_H ? */
