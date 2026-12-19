/*
 *  assetpluginBLEND: The shape keys of a mesh as morph targets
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHAPEKEYREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHAPEKEYREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#include "assetpluginBLEND_CBlendVertexGroups.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The shape keys of a mesh as morph targets. A relative key (the usual kind) is the positions of the mesh when its
 *  value is 1 and the other values are 0; its target is the difference to the key that it is relative to (the first
 *  key unless it names another). A key that has a vertex group scales its difference per vertex by the weight of the
 *  vertex in the group. The value of a key at the time of the file is the default weight of its target; its slider
 *  range, the key it is relative to, its vertex group and whether it is muted are put in the extras of the node.
 *  Keys of the absolute kind (a sequence of shapes in time) are not read.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendShapeKeyReader
{
    public:

    CBlendShapeKeyReader( ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds a morph target per key (not the reference key) to every submesh; 'sourceVertices' says which vertex of the
     *  Blender mesh each vertex of a submesh is. The number of targets that were added.
     */
    UInt32 Read( const CBlendStructView& mesh, const CBlendVertexGroups& groups, const GUCEF::vector< GUCEF::vector< UInt32 > >& sourceVertices, ASSETCONVERTER::CAssetMesh& out );

    /** Names the keys with their facts in the extras of a node: the array "shapeKeys" */
    static void WriteExtras( const CBlendStructView& mesh, CORE::CDataNode& extras );

    /** The key block structs of the mesh in the order of the file; empty for a mesh without keys */
    static void GetKeyBlocks( const CBlendStructView& mesh, CBlendStructView::TViewVector& blocks );

    private:

    CBlendShapeKeyReader( const CBlendShapeKeyReader& src );                /**< not implemented */
    CBlendShapeKeyReader& operator=( const CBlendShapeKeyReader& src );     /**< not implemented */

    private:

    ASSETCONVERTER::CConversionReport& m_report;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHAPEKEYREADER_H ? */
