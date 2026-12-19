/*
 *  assetpluginMAYA: CMayaMeshReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAMESHREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAMESHREADER_H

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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#include "assetpluginMAYA_CMayaConnectionIndex.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#include "AssetConverterLib_CPolygonMeshBuilder.h"
#define ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#endif /* ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H ? */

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
 *  The geometry of the mesh nodes of a Maya scene. A mesh node stores its points ("vt", with the offsets "pt"), its edges ("ed":
 *  the two points and whether the edge is smooth), its faces ("fc", as the text of the "polyFaces" type: "f" and a list of
 *  edges, a negative number is the edge with that number reversed, "mu" the texture coordinate indices of a face for a set),
 *  the texture coordinates of its sets ("uvst[n].uvsp") and the normals that were set on it ("n"). A mesh that is deformed or
 *  is the result of a polygon creation node stores none of it: the geometry is then that of the shape that its "inMesh"
 *  plug is connected to, through the deformers and history nodes between them.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaMeshReader
{
    public:

    CMayaMeshReader( const CMayaScene& scene, const CMayaConnectionIndex& connections );

    ~CMayaMeshReader();

    /** Whether the node holds points and faces */
    static bool HasStoredGeometry( const CMayaNode& node );

    /**
     *  The node that has the stored geometry of the shape, the shape itself or the shape at the start of its history; -1 when
     *  the history ends in a node that has none. 'skinCluster' receives the skin cluster in the history (-1 for none) and
     *  'history' the types of the nodes between the shape and the geometry.
     */
    Int32 FindGeometry( UInt32 shape, Int32& skinCluster, CORE::CString::StringVector& history ) const;

    /** Gives the geometry of the node to the builder; false with 'problem' for geometry that cannot be read. 'notes' receives what is left out */
    bool Prepare( const CMayaNode& geometry, ASSETCONVERTER::CPolygonMeshBuilder& builder, UInt32& faceCount, CORE::CString::StringVector& notes, CORE::CString& problem ) const;

    private:

    CMayaMeshReader( const CMayaMeshReader& src );
    CMayaMeshReader& operator=( const CMayaMeshReader& src );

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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAMESHREADER_H ? */
