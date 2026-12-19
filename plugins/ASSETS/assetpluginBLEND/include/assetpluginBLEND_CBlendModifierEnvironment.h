/*
 *  assetpluginBLEND: What a modifier needs to know about the scene around its object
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H
#include "assetpluginBLEND_CBlendCurveReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The facts about the scene that a modifier evaluator cannot read from its own struct: the matrices of objects (mirror
 *  object, array offset object, texture mapping object), the splines of a curve object, the file of an image, the weights of
 *  vertex groups and the joint of the other side of a rig. The scene builder implements it. Matrices are in the space of
 *  Blender (Z up), from the object to the world, with the parent chain and the parent inverse included.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendModifierEnvironment
{
    public:

    typedef CBlendCurveReader::TPathVector TPathVector;

    virtual ~CBlendModifierEnvironment() {}

    /** The object that a pointer of a modifier names, with a linked library resolved; an invalid view for no object */
    virtual CBlendStructView ResolveObject( const CBlendStructView& pointer ) = 0;

    /** The matrix from the space of the object to the world; false when the object has none */
    virtual bool GetObjectMatrix( const CBlendStructView& object, MATH::TFloat32Matrix4D& matrix ) = 0;

    /** The splines of a curve object, in the space of the object, as evaluated for renders */
    virtual bool GetCurvePaths( const CBlendStructView& curveObject, TPathVector& paths ) = 0;

    /** The VFS path of the file of an image of the file; false for an image without a file */
    virtual bool GetImagePath( const CBlendStructView& image, CORE::CString& vfsPath ) = 0;

    /**
     *  The weight of a vertex group at vertex 'vertex' of submesh 'subMesh' of the mesh as it was read (before the modifiers);
     *  false when the object has no group of that name or the mesh has no groups
     */
    virtual bool GetVertexGroupWeight( const CBlendStructView& object, const CORE::CString& group, UInt32 subMesh, UInt32 vertex, Float32& weight ) = 0;

    /** The joint of the skin of the object that belongs to the bone of the other side of the bone of 'joint'; -1 when there is none */
    virtual Int32 GetFlippedJoint( const CBlendStructView& object, UInt32 joint ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H ? */
