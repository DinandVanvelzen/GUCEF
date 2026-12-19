/*
 *  assetcookerOGRECOMMON: The properties that shared cook steps set on the scene a cooker writes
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  The scene writer of a cooker as the shared cook steps see it: they set properties on nodes and lights, by their index
 *  in the scene of the intermediate, and on the scene itself, before the scene is written.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CIScenePropertySink
{
    public:

    typedef GUCEF::map< UInt32, CORE::CString > TNameMap;   /**< the written name of a node by its index in the scene */

    virtual ~CIScenePropertySink() {}

    /** A property of a node; 'type' is the type name of the value ("str", "float", ...) */
    virtual void SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) = 0;

    /** A property of the scene of the asset; 'type' as for a node */
    virtual void SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) = 0;

    /** The cooked light profile file of a light */
    virtual void SetLightProfile( UInt32 light, const CORE::CString& resourceName ) = 0;

    /** The animations of a clip of the scene get "<prefix>/" before their names, which keeps those of a sequence apart in a scene with several assets */
    virtual void SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix ) = 0;

    /** The name of the animation of a clip on a node: "[<prefix>/]<clip>/<node>" */
    virtual CORE::CString GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const = 0;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */
