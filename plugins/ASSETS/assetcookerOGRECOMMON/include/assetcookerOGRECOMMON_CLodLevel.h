/*
 *  assetcookerOGRECOMMON: a level of detail of a cooked mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODLEVEL_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODLEVEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A level of detail of a cooked mesh: when it starts and what it shows */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLodLevel
{
    public:

    CLodLevel( void );

    /** The height of the object relative to the height of the screen at which the level starts */
    Float32 GetScreenRelativeHeight( void ) const;

    void SetScreenRelativeHeight( Float32 height );

    /** Manual levels: the resource name of the mesh of the level */
    const CORE::CString& GetManualMeshName( void ) const;

    void SetManualMeshName( const CORE::CString& name );

    /** Generated levels: the value of the reduction method */
    Float32 GetReduction( void ) const;

    void SetReduction( Float32 reduction );

    /** The screen relative height that the switch to this level is held back by on the way to a simpler level, 0 for none */
    Float32 GetHysteresis( void ) const;

    void SetHysteresis( Float32 hysteresis );

    private:

    Float32 m_screenRelativeHeight;
    CORE::CString m_manualMeshName;
    Float32 m_reduction;
    Float32 m_hysteresis;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODLEVEL_H ? */
