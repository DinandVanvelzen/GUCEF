/*
 *  AssetWorkbenchLib: what a stage backend can do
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

#ifndef ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#define ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  What a stage backend can do, as a set of flags. The user interface offers what the backend of the window has; a request for
 *  something it lacks is answered with an error that names the flag (GetName()).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageCapabilities
{
    public:

    enum ECapability
    {
        CAPABILITY_DIRECTSOURCEIMPORT = 0 ,   /**< source formats are imported at run time (a model is shown without a conversion) */
        CAPABILITY_SCENEFILES,   /**< scene files can be loaded */
        CAPABILITY_MATERIALPREVIEW,   /**< a material is shown on a sphere, a cube or a plane */
        CAPABILITY_SHADOWS,   /**< lights cast shadows */
        CAPABILITY_SKINWEIGHTDISPLAY,   /**< the weights of the joints are shown as colours on the surface */
        CAPABILITY_POSEEDITING,   /**< a pose and preview edits of joints are applied to a model */
        CAPABILITY_PARTICLES,   /**< particle templates are shown */
        CAPABILITY_EFFECTS,   /**< effect definitions are played */
        CAPABILITY_MULTIVIEW,   /**< the surface is divided in several views */
        CAPABILITY_ORTHOGRAPHIC,   /**< a view can be orthographic */
        CAPABILITY_BACKGROUNDIMAGE,   /**< a picture can be shown behind the content */
        CAPABILITY_BLOCKCOMPRESSEDTEXTURES,   /**< block compressed textures are read */
        CAPABILITY_FORCEDLOD,   /**< one level of detail of a model can be chosen */
        CAPABILITY_COUNT
    };

    /** No flag is set */
    CStageCapabilities( void );

    bool Has( ECapability capability ) const;

    void Set( ECapability capability, bool available );

    /** Every flag is set */
    void SetAll( void );

    void Clear( void );

    /** How many flags are set */
    UInt32 GetCount( void ) const;

    /** The name of a flag as written in messages ("directSourceImport"); "" for a value that is not a flag */
    static const char* GetName( ECapability capability );

    bool operator==( const CStageCapabilities& other ) const;
    bool operator!=( const CStageCapabilities& other ) const;

    private:

    UInt32 m_flags;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H ? */
