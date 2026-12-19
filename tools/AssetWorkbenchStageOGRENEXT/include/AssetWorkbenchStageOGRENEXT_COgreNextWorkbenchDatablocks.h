/*
 *  AssetWorkbenchStageOGRENEXT: the datablocks of the workbench on OgreNext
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
#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class HlmsDatablock;
}

#include <OgreColourValue.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The datablocks that the workbench makes for its own use on OgreNext, and the lookups of the datablocks of the HLMS that the
 *  stage objects share. Every call needs the Root of OgreNext and a registered HLMS of the kind it uses; without them it answers NULL.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextWorkbenchDatablocks
{
    public:

    /** The name of the datablock that draws nothing: it stands in for a sub mesh that is hidden */
    static const CORE::CString HiddenDatablockName;

    /** The name of the datablock that draws the colour of the vertices without lighting */
    static const CORE::CString VertexColourDatablockName;

    /** The default datablock of the physically based HLMS; the default datablock of the HLMS manager when that HLMS is not registered */
    static Ogre::HlmsDatablock* GetDefaultPbs( void );

    /**
     *  The datablock of that name from any HLMS, NULL when there is none. The default datablock of the HLMS manager is not
     *  a datablock of that name
     */
    static Ogre::HlmsDatablock* Find( const CORE::CString& name );

    /**
     *  A datablock of the unlit HLMS that draws nothing (the blend adds nothing to the target and nothing is written to the
     *  depth buffer), made once; NULL without the unlit HLMS
     */
    static Ogre::HlmsDatablock* EnsureHidden( void );

    /** A datablock of the unlit HLMS that draws the colour stream of the vertices (linear light) as it is, made once; NULL without the unlit HLMS */
    static Ogre::HlmsDatablock* EnsureVertexColour( void );

    /**
     *  A copy of a datablock under a new name whose polygons are drawn as lines. NULL when the copy cannot be made (a datablock
     *  of that name exists, or the HLMS of 'source' cannot clone). The caller removes it with Destroy()
     */
    static Ogre::HlmsDatablock* MakeWireframeCopy( const Ogre::HlmsDatablock& source, const CORE::CString& name );

    /** Removes a datablock made by MakeWireframeCopy(); the caller has no renderable that uses it any more */
    static void Destroy( const CORE::CString& name );

    /**
     *  A colour as the display shows it (sRGB encoded), as the linear light that the shaders and the clears of the stage work with:
     *  the surfaces of the stage have an sRGB format, which encodes what is written
     */
    static Ogre::ColourValue FromDisplay( Float32 red, Float32 green, Float32 blue, Float32 alpha = 1.0f );

    private:

    COgreNextWorkbenchDatablocks( void );
    COgreNextWorkbenchDatablocks( const COgreNextWorkbenchDatablocks& src );
    COgreNextWorkbenchDatablocks& operator=( const COgreNextWorkbenchDatablocks& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H ? */
