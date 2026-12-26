/*
 *  AssetWorkbenchLib: the settings of the weight paint brush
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

#ifndef ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#define ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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
 *  What the weight paint brush does: the mode, the radius in metres of the model, the
 *  strength, the value of the mode set, the falloff and how the distance is measured. The paint tool paints with them, the weight
 *  paint settings form shows and changes them and "rig paint" sets them.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP SWeightBrushSettings
{
    public:

    enum EMode
    {
        MODE_ADD = 0    ,   /**< the weight of the bone goes up */
        MODE_SUBTRACT   ,   /**< the weight of the bone goes down, the other bones of the vertex get it */
        MODE_SMOOTH     ,   /**< the weights of every bone move to the mean of the neighbours */
        MODE_SET        ,   /**< the weight of the bone goes to 'value' */
        MODE_COUNT
    };

    enum EFalloff
    {
        FALLOFF_SMOOTH = 0  ,   /**< 1 - smoothstep of the distance over the radius */
        FALLOFF_LINEAR      ,
        FALLOFF_CONSTANT    ,
        FALLOFF_COUNT
    };

    EMode mode;
    EFalloff falloff;
    Float32 radius;         /**< metres of the model; 0: not chosen yet (the tool takes a part of the size of the model) */
    Float32 strength;       /**< 0 .. 1: what the middle of the brush does in one stroke (smooth: in one dab) */
    Float32 value;          /**< 0 .. 1: the weight of MODE_SET */
    bool alongSurface;      /**< the distance from the point of the brush is measured along the surface, else straight */

    SWeightBrushSettings( void );

    /** Everything within its range (the radius is only kept from going negative) */
    void Clamp( void );

    /** The part of the strength at 'distance' from the middle of a brush of this radius: 0 .. 1 */
    Float32 GetFalloffAt( Float32 distance, Float32 brushRadius ) const;

    static const char* GetModeName( EMode mode );
    static const char* GetFalloffName( EFalloff falloff );
    /** The mode of a name in any case ("add", "subtract", "smooth", "set"); false for another */
    static bool ParseMode( const CORE::CString& name, EMode& mode );
    static bool ParseFalloff( const CORE::CString& name, EFalloff& falloff );

    bool IsEqual( const SWeightBrushSettings& other ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H ? */
