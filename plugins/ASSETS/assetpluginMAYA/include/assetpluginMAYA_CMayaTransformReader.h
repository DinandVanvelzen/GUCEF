/*
 *  assetpluginMAYA: CMayaTransformReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYATRANSFORMREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYATRANSFORMREADER_H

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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#include "assetpluginMAYA_CMayaNode.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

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
 *  The local transform of a transform or joint node of a Maya scene. Maya composes it for row vectors as
 *  Sp^-1 S Sh Sp St Rp^-1 Ro R Rp Rt T (scale pivot, scale, shear, scale pivot translation, rotate pivot, rotate axis, rotation,
 *  rotate pivot translation, translation), a joint has its joint orient after the rotation: the matrix here is the one for
 *  column vectors, the product in the opposite order. The rotation is the product of the three axis rotations in the rotate
 *  order of the node. Lengths stay in the unit of the scene, angles are read in the angle unit of the scene.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaTransformReader
{
    public:

    explicit CMayaTransformReader( const CMayaScene& scene );

    ~CMayaTransformReader();

    /** Whether the node type has a transform: "transform" or "joint" */
    static bool IsTransformType( const CORE::CString& type );

    /** The matrix of the node. The three optional arrays (x, y, z) replace the translation, rotation and scale of the node */
    MATH::TFloat64Matrix4D ReadMatrix( const CMayaNode& node, const Float64* translate, const Float64* rotate, const Float64* scale ) const;

    /** Whether the node has a shear */
    static bool HasShear( const CMayaNode& node );

    /** The three values of a vector attribute, from its compound attribute ("t") or its parts ("tx", "ty", "tz"); 'out' keeps its values for the parts the node does not have */
    static void ReadVector3( const CMayaNode& node, const char* compound, const char* x, const char* y, const char* z, Float64* out );

    private:

    CMayaTransformReader( const CMayaTransformReader& src );
    CMayaTransformReader& operator=( const CMayaTransformReader& src );

    const CMayaScene& m_scene;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYATRANSFORMREADER_H ? */
