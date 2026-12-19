/*
 *  AssetWorkbenchLib: a set of line segments that a stage draws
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

#ifndef ASSETWORKBENCHLIB_CISTAGELINESET_H
#define ASSETWORKBENCHLIB_CISTAGELINESET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#include "AssetWorkbenchLib_SStageLineVertex.h"
#define ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#endif /* ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#include "AssetWorkbenchLib_EStageVisibilityKind.h"
#define ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#endif /* ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H ? */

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

/** A named set of line segments in the content node of a stage: the grid, the axes, the bounds and the overlays (from GetLineObject() and FillLineObject()) */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageLineSet
{
    public:

    virtual ~CIStageLineSet();

    /** Replaces what the set draws; two consecutive vertices make one segment. The same number of vertices as before reuses the buffers */
    virtual void SetLines( const TStageLineVertexVector& lines ) = 0;

    virtual void Clear( void ) = 0;

    virtual void SetVisible( bool visible ) = 0;

    /** Which kind of thing the set is, for the views that leave a kind out */
    virtual void SetVisibilityKind( EStageVisibilityKind kind ) = 0;

    /**
     *  Hides the set while letters of this height (in the units of the stage) would be smaller on screen than they can be read, seen
     *  from the camera of the stage; judged before every picture of that camera. A height of zero or less takes the fading away
     */
    virtual void SetLetterFade( Float32 letterHeight ) = 0;

    protected:

    CIStageLineSet( void );

    private:

    CIStageLineSet( const CIStageLineSet& src );
    CIStageLineSet& operator=( const CIStageLineSet& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGELINESET_H ? */
