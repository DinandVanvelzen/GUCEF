/*
 *  assetpluginUNREAL: reads the MetaHuman DNA binary (the layers of a facial or body rig)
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#include "AssetConverterLib_CAssetRigLogic.h"
#define ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#endif /* ASSETCONVERTERLIB_CASSETRIGLOGIC_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
 *  The DNA binary of a MetaHuman rig (the face, from 5.7 also the body): big endian, "DNA", a generation and a version
 *  (2.5 and 2.8 are known), a table of sections (id, the version words of the layer, offset, size) and the sections.
 *  The layers that are decoded, each of which must end exactly at the end of its section:
 *  - desc: the descriptor (name, archetype, gender, age, metadata, units, coordinate system, LOD count, database name),
 *  - defn: the definition (the LOD mappings of joints, blend shapes, animated maps and meshes, the names of the controls,
 *    joints, blend shape channels, animated maps and meshes, the mesh to channel mapping, the joint hierarchy, the neutral
 *    translations and rotations of the joints),
 *  - bhvr: the behaviour (GUI to raw control conditions, PSD, the joint matrix, blend shape and animated map outputs),
 *  - geom: the geometry (per mesh positions, texture coordinates, normals, corner layouts, faces, skin weights, blend
 *    shape targets).
 *  - rbfb and rbfe: the RBF solvers with their poses, and the pose controls with what the poses write,
 *  - jbmd: the representation of the translation, rotation and scale outputs of every joint,
 *  - twsw: the twist and swing setups (per setup the blend weights, the output joints, the 4 input controls of the quaternion and
 *    the twist axis),
 *  - dsce: the rotation sequence and the per axis rotation signs of the Euler angles (and the face winding order),
 *  - mlbh: the machine learned behaviour: the names of the machine learned controls, the LOD mapping of the neural networks, the
 *    mesh regions with the networks of each, and the neural networks (each with a byte size that must match what it spans),
 *  - mlbe: the machine learned operation sets per type with their LOD mappings, and the machine learned joints.
 *  The other layers are kept as the bytes of their section, with their id and version words: their layout is not decoded, and a
 *  consumer names them as not evaluated. A layer whose bytes are all zero holds no entries: it is empty and not listed
 *  by GetUndecodedSectionIds().
 *  A file of another generation or version, or a layer that does not end where its section ends, is refused by name.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealDnaReader
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    static const UInt16 KnownGeneration = 2;

    /** An entry of the section table, with the bytes of sections that are not decoded */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SSection
    {
        public:

        CORE::CString id;               /**< four characters */
        UInt16 versionA;                /**< the two version words of the layer */
        UInt16 versionB;
        UInt32 offset;
        UInt32 size;
        GUCEF::vector< UInt8 > bytes;   /**< the section, kept for the layers that are not decoded */
        bool decoded;
        bool empty;                     /**< every byte of the section is zero: the layer holds no entries */

        SSection( void );
    };
    typedef GUCEF::vector< SSection > TSectionVector;

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SDescriptor
    {
        public:

        CORE::CString name;
        UInt16 archetype, gender, age;
        GUCEF::vector< std::pair< CORE::CString, CORE::CString > > metadata;
        UInt16 translationUnit;         /**< 0: centimetres, 1: metres */
        UInt16 rotationUnit;            /**< 0: degrees, 1: radians */
        UInt16 coordinateSystem[ 3 ];   /**< the directions of the x, y and z axis: 0 left, 1 right, 2 up, 3 down, 4 front, 5 back */
        UInt16 lodCount;
        UInt16 maxLod;
        CORE::CString complexity;
        CORE::CString databaseName;

        SDescriptor( void );
    };

    /** A mapping from levels of detail to the indices that are in use: 'lods' as the file states it, the indices per LOD */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLodMapping
    {
        TUInt16Vector lods;
        GUCEF::vector< TUInt16Vector > indices;
    };

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SDefinition
    {
        SLodMapping jointLods, blendShapeLods, animatedMapLods, meshLods;
        CORE::CString::StringVector guiControls, rawControls, joints, blendShapes, animatedMaps, meshes;
        TUInt16Vector meshOfChannel;            /**< the mesh of each entry of the mesh to blend shape channel mapping */
        TUInt16Vector channelOfMesh;            /**< and its channel */
        TUInt16Vector jointHierarchy;           /**< the parent of each joint, a root is its own parent */
        TFloatVector neutralTranslations[ 3 ];  /**< x, y, z of every joint */
        TFloatVector neutralRotations[ 3 ];     /**< degrees */
    };

    /** The behaviour: what CAssetRigLogic holds of it */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SBehavior
    {
        public:

        ASSETCONVERTER::CAssetRigLogic::SConditionalTable guiToRaw;
        UInt16 psdCount;
        TUInt16Vector psdRows, psdColumns;
        TFloatVector psdValues;
        UInt16 jointRows, jointColumns;
        ASSETCONVERTER::CAssetRigLogic::SJointGroup::TVector jointGroups;
        TUInt16Vector blendShapeLods, blendShapeInputs, blendShapeOutputs;
        TUInt16Vector animatedMapLods;
        ASSETCONVERTER::CAssetRigLogic::SConditionalTable rawToAnimatedMaps;

        SBehavior( void );
    };

    /**
     *  The RBF layers: 'solvers' and 'poses' as CAssetRigLogic holds them, with the radius in the rotation unit of the descriptor and the
     *  poses with their name and scale (rbfb) and the controls they read and write (rbfe). Pose output control k of the DNA is input
     *  (raw control count + PSD count + machine learned control count + k) of the behaviour. 'solverLods' maps levels of detail to lists of solvers.
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SRbf
    {
        public:

        SLodMapping solverLods;
        ASSETCONVERTER::CAssetRigLogic::SRbfSolver::TVector solvers;
        ASSETCONVERTER::CAssetRigLogic::SRbfPose::TVector poses;
        CORE::CString::StringVector poseControlNames;

        SRbf( void )
            : solverLods()
            , solvers()
            , poses()
            , poseControlNames()
        {}
    };

    /** A neural network of mlbh: the inputs it reads and the inputs it writes (the legacy form without mlbe types), and its layers */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SMlNetwork
    {
        public:

        TUInt16Vector outputIndices;
        TUInt16Vector inputIndices;
        ANIMATION::CRigLogicDefinition::SMlLayer::TVector layers;

        SMlNetwork( void )
            : outputIndices()
            , inputIndices()
            , layers()
        {}
    };

    /** A machine learned type of mlbe: per operation set its LOD mapping and its operations */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SMlType
    {
        GUCEF::vector< SLodMapping > setLods;
        GUCEF::vector< ANIMATION::CRigLogicDefinition::SMlOperation::TVector > sets;
    };

    /** The machine learned behaviour as mlbh and mlbe state it */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SMachineLearning
    {
        public:

        SLodMapping networkLods;
        GUCEF::vector< CORE::CString::StringVector > regionNames;          /**< per mesh its regions */
        GUCEF::vector< GUCEF::vector< TUInt16Vector > > regionNetworks;    /**< per mesh, per region the networks */
        GUCEF::vector< SMlNetwork > networks;
        GUCEF::vector< SMlType > types;
        TUInt16Vector jointParameterKeys, jointParameterValues, jointInputs, jointOutputs;

        SMachineLearning( void )
            : networkLods()
            , regionNames()
            , regionNetworks()
            , networks()
            , types()
            , jointOutputs()
        {}
    };

    /** The representation of the outputs of every joint (jbmd): 0 is the default (vector translation, Euler angle rotation, vector scale) */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SJointRepresentations
    {
        TUInt16Vector translation, rotation, scale;
    };

    /** A blend shape target of a mesh: the deltas of the positions it names */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SBlendShapeTarget
    {
        TFloatVector deltas[ 3 ];               /**< x, y, z per entry */
        TUInt32Vector vertices;                 /**< the position of the mesh each entry moves */
        UInt16 channel;
    };

    /** A mesh of the geometry. The corners are the layouts: corner c is position layoutPositions[ c ], texture coordinate layoutTexCoords[ c ] and normal layoutNormals[ c ] */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SMesh
    {
        public:

        UInt32 sizeMarker;
        TFloatVector positions[ 3 ];
        TFloatVector texCoords[ 2 ];
        TFloatVector normals[ 3 ];
        TUInt32Vector layoutPositions, layoutTexCoords, layoutNormals;
        TUInt32Vector faceStarts;               /**< faces + 1 entries into faceCorners */
        TUInt32Vector faceCorners;
        UInt16 maxInfluences;
        TUInt32Vector skinStarts;               /**< positions + 1 entries into skinWeights and skinJoints */
        TFloatVector skinWeights;
        TUInt16Vector skinJoints;
        GUCEF::vector< SBlendShapeTarget > targets;

        UInt32 GetPositionCount( void ) const;
        UInt32 GetFaceCount( void ) const;
    };
    typedef GUCEF::vector< SMesh > TMeshVector;

    CUnrealDnaReader( void );

    void Clear( void );

    /** Reads a DNA; false with the reason, naming the layer, in 'error'. Layers the file lacks are left empty (see Has...) */
    bool Read( const void* bytes, UInt64 size, CORE::CString& error );

    /** Whether the first bytes are a DNA signature */
    static bool IsDna( const void* bytes, UInt64 size );

    UInt16 GetGeneration( void ) const;
    UInt16 GetVersion( void ) const;
    const TSectionVector& GetSections( void ) const;
    const SSection* FindSection( const CORE::CString& id ) const;
    bool HasDefinition( void ) const;
    bool HasBehavior( void ) const;
    bool HasGeometry( void ) const;
    const SDescriptor& GetDescriptor( void ) const;
    const SDefinition& GetDefinition( void ) const;
    const SBehavior& GetBehavior( void ) const;
    const TMeshVector& GetMeshes( void ) const;

    bool HasRbf( void ) const;
    const SRbf& GetRbf( void ) const;

    /** The names of the pose controls of the RBF solvers (the first list of rbfe): inputs of the behaviour after the raw controls, the PSDs and the machine learned controls */
    const CORE::CString::StringVector& GetSolverPoseNames( void ) const;

    /** The names of the machine learned controls (the first list of mlbh): inputs of the behaviour after the raw controls and the PSDs */
    const CORE::CString::StringVector& GetMlControlNames( void ) const;

    /** The machine learned behaviour of mlbh and mlbe; empty lists when the layers are absent */
    const SMachineLearning& GetMachineLearning( void ) const;

    bool HasJointRepresentations( void ) const;
    const SJointRepresentations& GetJointRepresentations( void ) const;

    /** A twist or swing setup of twsw */
    class STwistSwing
    {
        public:

        TFloatVector blendWeights;                  /**< per output joint */
        TUInt16Vector outputJoints;
        TUInt16Vector inputControls;                /**< 4 controls: the quaternion x, y, z, w */
        UInt16 twistAxis;                           /**< 0 x, 1 y, 2 z */

        STwistSwing( void ) : twistAxis( 0 ) {}
    };
    typedef GUCEF::vector< STwistSwing > TTwistSwingVector;

    bool HasTwistSwing( void ) const;
    const TTwistSwingVector& GetTwists( void ) const;
    const TTwistSwingVector& GetSwings( void ) const;

    /** Whether the file has the descriptor extension layer dsce; without it the sequence is xyz and the signs are +1 */
    bool HasDescriptorExt( void ) const;

    /** The rotation sequence of dsce: 0 xyz, 1 xzy, 2 yxz, 3 yzx, 4 zxy, 5 zyx */
    UInt32 GetRotationSequence( void ) const;

    /** The rotation direction per axis of dsce, +1 or -1 */
    const Float32* GetRotationSigns( void ) const;

    /** The face winding order byte of dsce, -1 when the file does not store it */
    Int32 GetFaceWindingOrder( void ) const;

    /** The ids of the sections whose layout is not decoded, "rbfb, rbfe", empty for none */
    CORE::CString GetUndecodedSectionIds( void ) const;

    private:

    bool ReadDescriptor( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadDefinition( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadBehavior( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadGeometry( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadRbfSolvers( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadRbfPoses( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadMachineLearning( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadMachineLearningExt( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadJointRepresentations( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadTwistSwing( const UInt8* data, UInt32 size, CORE::CString& error );
    bool ReadDescriptorExt( const UInt8* data, UInt32 size, CORE::CString& error );

    UInt16 m_generation;
    UInt16 m_version;
    TSectionVector m_sections;
    bool m_hasDefinition;
    bool m_hasBehavior;
    bool m_hasGeometry;
    SDescriptor m_descriptor;
    SDefinition m_definition;
    SBehavior m_behavior;
    TMeshVector m_meshes;
    /** What rbfe states per pose, joined with the names and scales of rbfb once both layers are read */
    struct SPoseIo
    {
        TUInt16Vector inputControls, outputControls;
        TFloatVector outputWeights;
    };

    SRbf m_rbf;
    GUCEF::vector< SPoseIo > m_rbfPoseIo;
    bool m_hasRbfSolvers;
    bool m_hasRbfPoses;
    CORE::CString::StringVector m_mlControlNames;
    SMachineLearning m_ml;
    SJointRepresentations m_jointRepresentations;
    bool m_hasJointRepresentations;
    TTwistSwingVector m_twists;
    TTwistSwingVector m_swings;
    bool m_hasTwistSwing;
    bool m_hasDescriptorExt;
    UInt32 m_rotationSequence;
    Float32 m_rotationSigns[ 3 ];
    Int32 m_faceWindingOrder;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNAREADER_H ? */
