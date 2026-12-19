/*
 *  assetpluginMAYA: CMayaSkinReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASKINREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASKINREADER_H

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
 *  The skin cluster node of a Maya scene: the joints that influence the mesh (the world matrix plug of a joint connected to
 *  "matrix[n]" of the cluster), their bind pose inverse matrices ("bindPreMatrix[n]", sixteen numbers for row vectors) and the
 *  weights of each point ("weightList[point].weights[n]", the weight of the influence n).
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaSkinReader
{
    public:

    CMayaSkinReader( const CMayaScene& scene, const CMayaConnectionIndex& connections );

    ~CMayaSkinReader();

    /** Reads the influences of a skin cluster node; false for one without a joint */
    bool Open( UInt32 skinCluster );

    UInt32 GetInfluenceCount( void ) const;

    /** The node of the joint of an influence, -1 for an influence without one */
    Int32 GetInfluenceNode( UInt32 influence ) const;

    /** The inverse bind matrix of an influence for column vectors; false when the cluster has none for it */
    bool GetInverseBind( UInt32 influence, MATH::TFloat32Matrix4D& matrix ) const;

    /** The influences with a weight above zero for a point, with their weights */
    void GetWeights( UInt32 point, GUCEF::vector< UInt32 >& influences, GUCEF::vector< Float32 >& weights ) const;

    private:

    CMayaSkinReader( const CMayaSkinReader& src );
    CMayaSkinReader& operator=( const CMayaSkinReader& src );

    const CMayaScene& m_scene;
    const CMayaConnectionIndex& m_connections;
    Int32 m_skinCluster;
    GUCEF::vector< Int32 > m_influenceNodes;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASKINREADER_H ? */
