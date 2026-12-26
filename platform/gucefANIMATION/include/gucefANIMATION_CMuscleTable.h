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

#ifndef GUCEF_ANIMATION_CMUSCLETABLE_H
#define GUCEF_ANIMATION_CMUSCLETABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_CMUSCLEBODYPART_H
#include "gucefANIMATION_CMuscleBodyPart.h"
#define GUCEF_ANIMATION_CMUSCLEBODYPART_H
#endif /* GUCEF_ANIMATION_CMUSCLEBODYPART_H ? */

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
 *  The muscles of a muscle-space humanoid representation: per muscle its name,
 *  the name of its curve in a clip when that differs, the role of a rig profile it turns, the axis in the role frame,
 *  the angles in degrees that the values -1 and +1 map to (min and max, value 0 is 'center'),
 *  the sign that turns a positive value into a rotation by the right-hand rule about the axis, and the index (0 to 2)
 *  of the degree of freedom under which an avatar description states the limits of the muscle.
 *
 *  Value 0 is the middle of the range of a muscle, not the reference pose: 'reference' is the angle the muscle has in
 *  the reference pose (T-pose), before the sign. The rotation of a role is its turn from there.
 *
 *  Axes in the role frame, from the role direction d of the profile and the forward and up axes of the profile space:
 *  - AXIS_TWIST: about d;
 *  - AXIS_FRONTBACK: about normalize( d x forward ), or normalize( d x up ) when d is (nearly) along forward; a
 *    positive angle tilts d towards forward (towards up for a d along forward);
 *  - AXIS_SIDE: about d x (the front-back axis).
 *  With the reference pose of an avatar they follow the direction of its bones, except for muscles with 'fixedAxes',
 *  which keep the direction of the profile.
 *
 *  The table also names the curves of the body position and rotation ("RootT", "RootQ"), the body position of the
 *  reference pose in units of its height, the parts of the body whose centre of mass that position is (CMuscleBodyPart;
 *  without parts it is the position of the root role), and whether the root curves are in a left-handed space whose
 *  X axis is mirrored against the profile space (mirrorX).
 *
 *  As a document (.muscles.json): format "muscletable", version 1, "id", "profile", "mirrorX", "root" { "position",
 *  "rotation", "referencePosition" } and "muscles", an array of objects with "name", optional "curve", "role", "axis"
 *  ("twist", "frontBack", "side"), "min", "max", optional "center" (default 0), "sign", "dof", optional
 *  "reference" (default 0) and "fixedAxes" (default false). Optional "body", an array of objects with "role", "mass",
 *  "position" (three numbers), optional "aim" and "massTo" (roles).
 *
 *  The table "humanoid.muscles" is compiled in (CreateBuiltIn()); the data folder of the module (rigprofiles) holds the
 *  same table as a file.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMuscleTable : public CORE::CIDataNodeSerializable
{
    public:

    enum EAxis
    {
        AXIS_TWIST = 0      ,
        AXIS_FRONTBACK      ,
        AXIS_SIDE           ,

        AXIS_COUNT
    };
    typedef enum EAxis TAxis;

    class GUCEF_ANIMATION_PUBLIC_CPP SMuscle
    {
        public:

        CORE::CString name;
        CORE::CString curveName;        /**< the name of the curve in a clip, empty when it is the name */
        CORE::CString role;
        TAxis axis;
        Float32 minDegrees;             /**< the angle of value -1, usually negative */
        Float32 maxDegrees;             /**< the angle of value +1 */
        Float32 centerDegrees;          /**< the angle of value 0 */
        Float32 sign;                   /**< +1 or -1 */
        UInt32 dof;                     /**< 0 to 2 */
        Float32 referenceDegrees;       /**< the angle in the reference pose, before the sign */
        bool fixedAxes;                 /**< whether the axes keep the direction of the profile, whatever that of the bone is */

        SMuscle( void );

        /** The angle in degrees of a muscle value: centre + value * ( value < 0 ? -min : max ) */
        Float32 GetAngle( Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    };
    typedef GUCEF::vector< SMuscle > TMuscleVector;
    typedef GUCEF::vector< CMuscleBodyPart > TBodyPartVector;

    static const char* const FormatName;        /**< "muscletable" */
    static const UInt32 FormatVersion = 1;
    static const char* const HumanoidId;        /**< "humanoid.muscles" */

    CMuscleTable( void );

    virtual ~CMuscleTable() GUCEF_VIRTUAL_OVERRIDE;

    void Clear( void );

    void SetId( const CORE::CString& id );

    const CORE::CString& GetId( void ) const;

    void SetProfileId( const CORE::CString& profileId );

    const CORE::CString& GetProfileId( void ) const;

    /** False for an empty or duplicate name or curve name, an unknown axis, a dof above 2 or a sign other than +-1 */
    bool AddMuscle( const SMuscle& muscle );

    UInt32 GetMuscleCount( void ) const;

    /** 'index' must be below GetMuscleCount() */
    const SMuscle& GetMuscle( UInt32 index ) const;

    /** Changes the limits of a muscle (an avatar with its own limits); false for an index out of range */
    bool SetLimits( UInt32 index, Float32 minDegrees, Float32 maxDegrees, Float32 centerDegrees );

    /** The index of the muscle with this name or curve name, -1 when there is none */
    Int32 FindMuscle( const CORE::CString& name ) const;

    /** False for an empty or duplicate role or a negative mass */
    bool AddBodyPart( const CMuscleBodyPart& part );

    /** The parts of the body, empty when the body position is that of the root role */
    const TBodyPartVector& GetBodyParts( void ) const;

    void SetRootCurves( const CORE::CString& positionCurve, const CORE::CString& rotationCurve );

    /** The base name of the body position curves ("RootT": "RootT.x", "RootT.y", "RootT.z") */
    const CORE::CString& GetRootPositionCurve( void ) const;

    /** The base name of the body rotation curves ("RootQ": "RootQ.x" to "RootQ.w") */
    const CORE::CString& GetRootRotationCurve( void ) const;

    void SetReferenceRootPosition( const MATH::TFloat32Vector3D& position );

    /** The body position of the reference pose, in units of the height of the source and the source space */
    const MATH::TFloat32Vector3D& GetReferenceRootPosition( void ) const;

    void SetMirrorX( bool mirrorX );

    bool GetMirrorX( void ) const;

    /** "twist", "frontBack", "side" */
    static const char* AxisToString( TAxis axis );

    /** False for another text */
    static bool StringToAxis( const CORE::CString& text, TAxis& axis );

    /** The compiled-in table with the id; false, leaving 'table' empty, for an id that is not compiled in */
    static bool CreateBuiltIn( const CORE::CString& id, CMuscleTable& table );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the form Serialize() writes; invalid data fails and leaves the table unchanged */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TIndexMap;

    CORE::CString m_id;
    CORE::CString m_profileId;
    TMuscleVector m_muscles;
    TIndexMap m_index;              /**< names and curve names to the muscle */
    TBodyPartVector m_bodyParts;
    CORE::CString m_rootPositionCurve;
    CORE::CString m_rootRotationCurve;
    MATH::TFloat32Vector3D m_referenceRootPosition;
    bool m_mirrorX;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMUSCLETABLE_H ? */
