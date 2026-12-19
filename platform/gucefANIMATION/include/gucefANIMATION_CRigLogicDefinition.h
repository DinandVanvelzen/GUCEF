/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The behaviour of a facial rig: how control values become joint deltas, blend shape weights and animated map
 *  weights (the form of the DNA behaviour layer). Evaluated by CRigLogicInstance. A value type.
 *
 *  Controls: the GUI controls are the inputs a person or an animation drives; the conditional table 'guiToRaw' turns
 *  them into the raw controls. The pose space deformer (PSD) values are products of raw controls. Raw controls and
 *  PSD values together form one input vector for everything after them: index i below the raw control count is raw
 *  control i, index rawCount + k is PSD value k.
 *
 *  Per level of detail (LOD) the rows, blend shape entries or table entries in use are the first lods[ lod ] of their
 *  list (a LOD beyond the list uses the last count, an empty list uses everything).
 *
 *  Joint outputs: joint j of the rig owns the outputs j * OutputsPerJoint + { 0..2 translation, 3..5 rotation in
 *  degrees, 6..8 scale }. The joint matrix is stored in groups; group g holds the rows named by 'outputs' and the
 *  columns named by 'inputs' as a dense block, row-major, one row per output.
 *
 *  The neutral pose of the joints (at rest) is 3 translation floats per joint and the rotation per joint as 3 Euler
 *  angles in degrees about the fixed axes in the order of 'rotationOrder' (the first letter turns first), or as a
 *  quaternion xyzw (4 floats) when 'neutralRotationsAreQuaternions' is set.
 *
 *  The persistent form (file extension ".guprig") is the chunked file of CAnimationChunkWriter, magic "GUPRIGLG",
 *  version 1.0, one chunk per section.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicDefinition
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;

    static const UInt32 OutputsPerJoint = 9;
    static const UInt32 InvalidIndex = 0xFFFFFFFFu;

    static const char* const Magic;                     /**< MagicSize bytes of the file form */
    static const char* const FileExtension;
    static const UInt16 VersionMajor = 1;
    static const UInt16 VersionMinor = 0;

    /** An entry per row: control 'inputs[ i ]' in [ from, to ] adds slope * value + cut to 'outputs[ i ]'. The layout of the table in the file */
    struct SConditionalTable
    {
        TUInt16Vector inputs;
        TUInt16Vector outputs;
        TFloat32Vector from;
        TFloat32Vector to;
        TFloat32Vector slope;
        TFloat32Vector cut;

        SConditionalTable( void );

        bool HasConsistentSizes( void ) const;
    };

    /** A block of the joint matrix. The layout of a group in the file */
    struct SJointGroup
    {
        typedef GUCEF::vector< SJointGroup > TVector;

        TUInt16Vector lods;                             /**< per LOD the number of rows in use */
        TUInt16Vector inputs;                           /**< the columns */
        TUInt16Vector outputs;                          /**< the rows */
        TFloat32Vector values;                          /**< outputs.size() rows of inputs.size() values */
        TUInt16Vector joints;                           /**< the joints the group moves */

        SJointGroup( void );
    };

    /** Everything the definition holds; the layout of the file */
    struct SContent
    {
        CORE::CString name;
        UInt32 lodCount;
        bool clampRawControls;                          /**< raw control values are limited to [ 0, 1 ] after the mapping from the GUI controls */

        CORE::CString::StringVector guiControls;
        CORE::CString::StringVector rawControls;
        CORE::CString::StringVector blendShapes;
        CORE::CString::StringVector animatedMaps;
        CORE::CString::StringVector jointNames;         /**< one per joint of the rig: the name of the bone it moves */

        TFloat32Vector neutralTranslations;             /**< 3 per joint */
        TFloat32Vector neutralRotations;                /**< 3 (Euler degrees) or 4 (quaternion xyzw) per joint */
        bool neutralRotationsAreQuaternions;
        CORE::CString rotationOrder;                    /**< three axis letters */

        SConditionalTable guiToRaw;
        SConditionalTable rawToAnimatedMaps;            /**< inputs index the raw controls and PSD values together */
        TUInt16Vector animatedMapLods;                  /**< per LOD the number of entries of rawToAnimatedMaps in use */

        UInt32 psdCount;
        TUInt16Vector psdRows;                          /**< per entry the PSD value it belongs to */
        TUInt16Vector psdColumns;                       /**< per entry the raw control it reads */
        TFloat32Vector psdValues;                       /**< per entry its factor */

        UInt32 jointRows;                               /**< OutputsPerJoint times the joint count */
        UInt32 jointColumns;                            /**< the raw control count plus the PSD count */
        SJointGroup::TVector jointGroups;

        TUInt16Vector blendShapeLods;                   /**< per LOD the number of entries in use */
        TUInt16Vector blendShapeInputs;                 /**< per entry the index into raw controls and PSD values */
        TUInt16Vector blendShapeOutputs;                /**< per entry the blend shape it sets */

        SContent( void );
    };

    CRigLogicDefinition( void );

    const SContent& GetContent( void ) const;

    /** Replaces the content; the definition is not checked, see IsValid() */
    void SetContent( const SContent& content );

    UInt32 GetJointCount( void ) const;

    /**
     *  Whether sizes and indices agree: tables of one size with indices inside their lists, PSD entries inside
     *  the PSD and raw control counts, joint groups of outputs x inputs values with outputs inside the rows and
     *  inputs inside the columns, one neutral entry per joint, LOD lists of non-decreasing counts inside their lists.
     *  The problem tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes the file form; false when the definition is not valid or does not fit 32 bits */
    bool Write( CORE::CDynamicBuffer& out, CORE::CString& problem ) const;

    /** Reads the file form; the definition is left unchanged when it fails */
    bool Read( const void* data, UInt32 size, CORE::CString& problem );

    private:

    SContent m_content;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */
