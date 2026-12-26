/*
 *  assetpluginUNREAL: turns the DNA of a MetaHuman into a skinned face with blend shapes and a rig logic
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H
#include "assetpluginUNREAL_CUnrealDnaReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H
#include "assetpluginUNREAL_CUnrealCharacterAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Puts the face of a DNA in a scene, in the units and axes of the engine (centimetres, Z up, left handed: the DNA of a
 *  MetaHuman has x to the left of the character, y up and z to the front, so a DNA vector (x, y, z) is (x, z, y) here):
 *  - the joints of the DNA are merged into the skin by name (those the skin has stay as they are, the others are added
 *    below their parent with the neutral pose of the DNA); a DNA without a skin to join gets one of its own;
 *  - per level of detail one mesh holding a submesh per DNA mesh of that level, skinned on all the influences of the
 *    DNA, with a material per kind of mesh named "<character>_<kind>" (head, teeth, eyeLeft, ...);
 *  - the blend shape targets of a mesh as morph targets named by their channel, the normal deltas being the difference
 *    of the area weighted normals of base plus delta and of the base;
 *  - the behaviour as a CAssetRigLogic on the skin: the controls, the joint matrix, the outputs, the neutral pose, in the
 *    axes of the engine, with the RBF solvers and their poses (the radius in radians), the machine learned control names
 *    and the pose control names (solverInputCount is their sum), the twists and swings, the joint representations (quaternion joints) and the machine learned behaviour (mlbh, mlbe; see
 *    CAssetRigLogic::ml); the layers that have no evaluation (joints with a translation or scale representation other than a vector, a
 *    rotation representation other than Euler angles or a quaternion) are named in the report and mark the rig so that it is not converted
 *    into a runtime definition.
 *  The neutral translations of the joints are local to the parent or in world space: the joints the skin already has
 *  decide it (the reading under which their positions agree), a DNA that shares none is read as local.
 *  The joint frames of the skin can be those of the DNA turned by one rotation O (the frames of the body of a MetaHuman are those of
 *  its face turned by 90 degrees about X). When all shared joints agree on one O that maps axes onto axes, every pose of the DNA
 *  (neutral translations and rotations, translation, rotation and scale rows of the joint matrix) is converted to the frames of the
 *  skin (v to O^T v, R to O^T R O), which puts the added joints where the DNA has them. Joints that do not agree are left as they are
 *  and named in the report.
 *  Refused by name: units other than centimetres and degrees, a coordinate system other than left, up, front.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealDnaConverter
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SFaceResult
    {
        public:

        UInt32 rootNode;                    /**< the node the face hangs under */
        UInt32 skinIndex;                   /**< the skin the face is skinned on */
        UInt32 holderNode;                  /**< the node that holds the levels of the face */
        UInt32 meshFirst;                   /**< the scene mesh of LOD 0 of the face; the levels follow */
        UInt32 levelCount;
        TUInt32Vector skinJointOfDnaJoint;  /**< the joint of the skin of every joint of the DNA */
        UInt32 mergedJoints;                /**< joints of the DNA that the skin had */
        UInt32 addedJoints;
        UInt32 morphTargets;                /**< on all meshes of all levels */
        Int32 rigLogic;                     /**< the rig logic of the scene, -1 for none */
        Int32 headMaterial;                 /**< the material of the head mesh, -1 for none */
        bool worldTranslations;             /**< the neutral translations were read as world space */
        bool frameConverted;                /**< the joint frames of the skin differ from those of the DNA by one rotation that the rig and the added joints were converted by */

        SFaceResult( void );
    };

    /**
     *  @param assembly the character the face joins (its skin and nodes), null for a face on a skeleton of its own
     *  @return false when the DNA has no definition or geometry, or is refused by name; the reason is in the report
     */
    static bool AddFace( const CUnrealDnaReader& dna                          ,
                         const CORE::CString& characterName                   ,
                         const CUnrealCharacterAssembler::SResult* assembly   ,
                         ASSETCONVERTER::CAssetScene& scene                   ,
                         ASSETCONVERTER::CConversionReport& report            ,
                         SFaceResult& out                                     );

    /**
     *  The rig of a body DNA (5.7 characters) on the skin of the assembled character: the joints merge into the skin by name, the
     *  behaviour (raw controls, joint matrix, RBF solvers with their poses, twist and swing, quaternion joints, machine learned layers) becomes a
     *  CAssetRigLogic named "<character>_body", in the axes and frames of the skin as the face is. No meshes are added: the body of the
     *  character is its skeletal mesh. SFaceResult::skinJointOfDnaJoint and rigLogic are set, the mesh members are not.
     *  @return false when the DNA has no definition or is refused by name; the reason is in the report
     */
    static bool AddBodyRig( const CUnrealDnaReader& dna                          ,
                            const CORE::CString& characterName                   ,
                            const CUnrealCharacterAssembler::SResult& assembly   ,
                            ASSETCONVERTER::CAssetScene& scene                   ,
                            ASSETCONVERTER::CConversionReport& report            ,
                            SFaceResult& out                                     );

    /**
     *  Hides the triangles of the body that the face replaces: the submeshes of the body whose material carries the head
     *  tile of the combined body (the name ends in _UDIM1001), in a hidden face set that is active.
     *  @return the number of triangles hidden
     */
    static UInt32 HideBodyHead( const CUnrealCharacterAssembler::SResult& assembly, const CORE::CString& setName, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** The area weighted normals of the vertices of a triangle list, of unit length (0 for a vertex without area) */
    static void ComputeNormals( const TFloatVector& positions, const TUInt32Vector& indices, TFloatVector& normals );

    /** The kind of a DNA mesh from its name: "head_lod0_mesh" is "head" */
    static CORE::CString GetMeshKind( const CORE::CString& meshName );

    private:

    /** AddFace() and AddBodyRig(): 'rigOnly' leaves out the meshes, the levels and the morph targets */
    static bool AddDna( const CUnrealDnaReader& dna                          ,
                        const CORE::CString& characterName                   ,
                        const CUnrealCharacterAssembler::SResult* assembly   ,
                        bool rigOnly                                         ,
                        ASSETCONVERTER::CAssetScene& scene                   ,
                        ASSETCONVERTER::CConversionReport& report            ,
                        SFaceResult& out                                     );

    CUnrealDnaConverter( void );     /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H ? */
