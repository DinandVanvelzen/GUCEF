/*
 *  assetpluginMAYA: CMayaAnimationReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMATIONREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMATIONREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#include "assetpluginMAYA_CMayaConnectionIndex.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMCURVE_H
#include "assetpluginMAYA_CMayaAnimCurve.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMCURVE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMCURVE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Finds the animation curves of a Maya scene and reads their keys. A curve node ("animCurveTL" for lengths, "animCurveTA" for
 *  angles, "animCurveTU" for numbers without a unit) has its keys in "ktv" as frame and value, and the types of the
 *  tangents in "kit" and "kot". The frames are frames of the time unit of the scene, the values are in the units of the scene.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaAnimationReader
{
    public:

    CMayaAnimationReader( const CMayaScene& scene, const CMayaConnectionIndex& connections );

    ~CMayaAnimationReader();

    /** Whether the node type is that of an animation curve */
    static bool IsCurveType( const CORE::CString& type );

    /** The node of the curve that drives the attribute of a node; -1 for none */
    Int32 FindCurveFor( UInt32 node, const char* key ) const;

    /** Reads the keys of a curve node; false for a node that is no curve or has no keys */
    bool ReadCurve( UInt32 curveNode, CMayaAnimCurve& curve ) const;

    private:

    CMayaAnimationReader( const CMayaAnimationReader& src );
    CMayaAnimationReader& operator=( const CMayaAnimationReader& src );

    const CMayaScene& m_scene;
    const CMayaConnectionIndex& m_connections;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMATIONREADER_H ? */
