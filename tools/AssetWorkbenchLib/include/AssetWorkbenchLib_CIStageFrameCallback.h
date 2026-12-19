/*
 *  AssetWorkbenchLib: the callback of the frames a backend draws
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

#ifndef ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#define ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Told by a backend at the start of every frame of its line's Root; replaces the use of the frame listeners of the engine */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageFrameCallback
{
    public:

    virtual ~CIStageFrameCallback();

    /** On the render thread; 'secondsSinceLastFrame' is the time between this frame and the one before it */
    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) = 0;

    protected:

    CIStageFrameCallback( void );

    private:

    CIStageFrameCallback( const CIStageFrameCallback& src );
    CIStageFrameCallback& operator=( const CIStageFrameCallback& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H ? */
