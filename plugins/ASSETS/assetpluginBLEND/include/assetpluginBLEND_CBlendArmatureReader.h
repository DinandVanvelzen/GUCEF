/*
 *  assetpluginBLEND: The skeletons of the armature objects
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  The skeletons of the armature objects of a file. A bone is a node below the node of the armature object (below
 *  its parent bone when it has one) whose transform is the rest pose of the bone relative to its parent, from the
 *  armature space matrix of the bone (Bone.arm_mat, whose Y axis runs along the bone from head to tail). The deform
 *  bones (all but those with the "deform" option off) are the joints of a skin, in the order of the bones; the weights
 *  of a mesh name the joints by the name of the vertex group, which has the name of the bone.
 *
 *  The inverse bind matrix of a joint is the inverse of the world matrix of its bone at rest times the world matrix of
 *  the mesh node, as glTF has it: the vertices of the mesh keep the space of the mesh and the skin carries it to the bones.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendArmatureReader
{
    public:

    /** A bone of an armature */
    class CBone
    {
        public:

        CBone( void );
        CBone( const CORE::CString& name, Int32 parent, const MATH::TFloat32Matrix4D& armatureMatrix, const MATH::TFloat32Transform3D& restLocal, Float32 length, bool isDeform );

        const CORE::CString& GetName( void ) const;

        /** The index of the parent bone in the armature, -1 for a bone that is a child of the armature itself */
        Int32 GetParent( void ) const;

        /** The rest pose in the space of the armature */
        const MATH::TFloat32Matrix4D& GetArmatureMatrix( void ) const;

        /** The rest pose relative to the parent bone (or to the armature) */
        const MATH::TFloat32Transform3D& GetRestLocal( void ) const;

        /** The distance from the head to the tail along the Y axis of the bone */
        Float32 GetLength( void ) const;

        bool IsDeform( void ) const;

        /** The node of the bone in the scene, -1 until the nodes are added */
        Int32 GetNode( void ) const;
        void SetNode( Int32 node );

        private:

        CORE::CString m_name;
        Int32 m_parent;
        MATH::TFloat32Matrix4D m_armatureMatrix;
        MATH::TFloat32Transform3D m_restLocal;
        Float32 m_length;
        bool m_isDeform;
        Int32 m_node;
    };

    /** The bones of one armature object, parents before their children, and the joints of its skins */
    class CArmature
    {
        public:

        CArmature( void );

        void AddBone( const CBone& bone );

        UInt32 GetBoneCount( void ) const;
        const CBone& GetBone( UInt32 index ) const;
        CBone& GetBone( UInt32 index );

        /** The index of the bone with the name, -1 when there is none */
        Int32 FindBone( const CORE::CString& name ) const;

        /** The deform bones are the joints; the joint of a bone, -1 for a bone that does not deform */
        UInt32 GetJointCount( void ) const;
        Int32 GetJointOfBone( UInt32 bone ) const;
        Int32 GetBoneOfJoint( UInt32 joint ) const;

        /** The node of the armature object, -1 until it is known */
        Int32 GetNode( void ) const;
        void SetNode( Int32 node );

        private:

        GUCEF::vector< CBone > m_bones;
        GUCEF::vector< Int32 > m_jointOfBone;
        GUCEF::vector< Int32 > m_boneOfJoint;
        Int32 m_node;
    };

    CBlendArmatureReader( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** Reads the bones of an armature object (the key names the object); the index of the armature, -1 when the object has no bones */
    Int32 Describe( UInt64 key, const CBlendStructView& armatureObject );

    UInt32 GetArmatureCount( void ) const;
    const CArmature& GetArmature( UInt32 index ) const;

    /** The armature of the key, -1 when none was described */
    Int32 Find( UInt64 key ) const;

    /** Adds the node of every bone of the armature below the node of the armature object */
    void AddNodes( UInt32 armature, UInt32 armatureNode );

    /** Whether the bone nodes were added */
    bool HasNodes( UInt32 armature ) const;

    /** Adds a skin of the deform bones for a mesh node and sets it on the node; the index of the skin, -1 without joints */
    Int32 AddSkin( UInt32 armature, UInt32 meshNode, const CORE::CString& name );

    /**
     *  Sets the joints and weights of the vertices of the submeshes from the vertex groups: per vertex the groups that
     *  are the name of a deform bone, strongest first, as many as the vertex with the most has, normalised to a sum of 1.
     *  A vertex that no deform bone has a weight on keeps weights of 0. 'sourceVertices' says which vertex of the Blender
     *  mesh each vertex of a submesh is. The number of vertices without weights.
     */
    UInt32 ApplyWeights( UInt32 armature, const CBlendVertexGroups& groups, const GUCEF::vector< GUCEF::vector< UInt32 > >& sourceVertices, ASSETCONVERTER::CAssetMesh& mesh ) const;

    private:

    CBlendArmatureReader( const CBlendArmatureReader& src );                /**< not implemented */
    CBlendArmatureReader& operator=( const CBlendArmatureReader& src );     /**< not implemented */

    static void ReadBones( const CBlendStructView::TViewVector& bones, Int32 parent, const MATH::TFloat32Matrix4D& parentMatrix, CArmature& armature );

    private:

    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    GUCEF::vector< CArmature > m_armatures;
    GUCEF::vector< UInt64 > m_keys;
    GUCEF::vector< UInt8 > m_hasNodes;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H ? */
