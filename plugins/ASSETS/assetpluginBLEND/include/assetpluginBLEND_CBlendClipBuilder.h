/*
 *  assetpluginBLEND: Builds the animation clip of an action from its curves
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCLIPBUILDER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCLIPBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATION_H
#include "AssetConverterLib_CAssetAnimation.h"
#define ASSETCONVERTERLIB_CASSETANIMATION_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H
#include "assetpluginBLEND_CBlendFCurve.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H ? */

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
 *  Builds the animation clip of one action from its curves, for the targets that the caller defines: transform targets
 *  (a node of an object or of a bone, with the static values of the properties that the action does not animate) and
 *  weights targets (the morph targets of a mesh node). The caller routes every curve to a property and a component.
 *
 *  A channel keeps the keys of the curves when all its curves share their key frames and one interpolation and, for
 *  Bezier segments, have their handles at a third of the segment (the segment is then the cubic Hermite spline of glTF);
 *  else the channel is sampled at every whole frame between its first and last key. Rotations of the Euler and the
 *  axis angle kind are always sampled, to quaternions. A target property is the Blender property of the target; the
 *  prefix maps it to the transform of the node (the parent inverse matrix of an object or the rest pose of a bone).
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendClipBuilder
{
    public:

    /** The properties of a transform; rotation properties of the other rotation modes than the one of the target are not used */
    enum EProperty
    {
        PROPERTY_LOCATION = 0,
        PROPERTY_EULER,
        PROPERTY_QUATERNION,            /**< w, x, y, z as Blender has it */
        PROPERTY_AXISANGLE,             /**< the angle, then the axis x, y, z as Blender has it */
        PROPERTY_SCALE,
        PROPERTY_COUNT
    };

    /**
     *  The fixed part of the matrix of a node that is in front of the animated location, rotation and scale: the parent
     *  inverse matrix of an object or the rest pose of a bone (the transform), and the delta transforms of an object.
     *  The location, rotation and scale of the node are then linear in those of Blender.
     */
    class CPrefix
    {
        public:

        CPrefix( void );
        explicit CPrefix( const MATH::TFloat32Transform3D& transform );

        void SetDelta( const Float32* location, const MATH::TFloat32Quaternion& rotation, const Float32* scale );

        /** The location of the node; a tangent is mapped without the offsets */
        void MapTranslation( const Float32* in, Float32* out, bool isTangent ) const;

        /** The rotation of the node (x, y, z, w in and out) */
        void MapRotation( const Float32* in, Float32* out ) const;

        void MapScale( const Float32* in, Float32* out ) const;

        private:

        MATH::TFloat32Transform3D m_transform;
        Float32 m_deltaLocation[ 3 ];
        MATH::TFloat32Quaternion m_deltaRotation;
        Float32 m_deltaScale[ 3 ];
    };

    /**
     *  How the frames of an action map to the frames of the timeline: a strip of the NLA shows the action from its first
     *  to its last frame starting at a frame of the timeline, scaled, and possibly repeated. The identity for an action that plays directly.
     */
    class CTimeMap
    {
        public:

        CTimeMap( void );
        CTimeMap( Float32 start, Float32 actionStart, Float32 actionEnd, Float32 scale, Float32 repeat );

        Float32 ToTimeline( Float32 actionFrame ) const;
        Float32 ToAction( Float32 timelineFrame ) const;
        Float32 GetScale( void ) const;
        Float32 GetStart( void ) const;

        /** Whether the strip repeats the action */
        bool IsRepeated( void ) const;

        /** The frame of the timeline where the repeated strip ends */
        Float32 GetRepeatEnd( void ) const;

        private:

        Float32 m_start;
        Float32 m_actionStart;
        Float32 m_actionEnd;
        Float32 m_scale;
        Float32 m_repeat;
    };

    CBlendClipBuilder( ASSETCONVERTER::CConversionReport& report, const CORE::CString& name, Float32 frameRate );

    void SetTimeMap( const CTimeMap& map );

    /** Adds a curve; the index to refer to it */
    UInt32 AddCurve( const CBlendFCurve& curve );

    /** Adds the target of a node; 'subject' names it in the report; 'rotationMode' is the one of Blender (0 quaternion, 1 to 6 Euler, -1 axis angle) */
    UInt32 AddTransformTarget( UInt32 node, const CORE::CString& subject, Int64 rotationMode, const CPrefix& prefix );

    /** The value that a property has where no curve animates one of its components */
    void SetBase( UInt32 target, EProperty property, UInt32 component, Float32 value );

    /** Routes a curve to a component of a property of a target */
    void SetCurve( UInt32 target, EProperty property, UInt32 component, UInt32 curve );

    /** Adds the weights of the morph targets of a mesh node */
    UInt32 AddWeightsTarget( UInt32 node );

    /** Routes a curve to the weight of the morph target with the name */
    void AddWeightCurve( UInt32 target, const CORE::CString& targetName, UInt32 curve );

    /** Builds the clip; false when no curve was routed to anything that can be exported */
    bool Finish( ASSETCONVERTER::CAssetAnimation& out );

    private:

    CBlendClipBuilder( const CBlendClipBuilder& src );                  /**< not implemented */
    CBlendClipBuilder& operator=( const CBlendClipBuilder& src );       /**< not implemented */

    static const UInt32 MaxComponents = 4;

    enum EKind
    {
        KIND_TRANSLATION = 0,
        KIND_SCALE,
        KIND_QUATERNION,
        KIND_EULER,
        KIND_AXISANGLE,
        KIND_WEIGHTS
    };

    class CTransformTarget
    {
        public:

        CTransformTarget( UInt32 node, const CORE::CString& subject, Int64 rotationMode, const CPrefix& prefix );

        UInt32 GetNode( void ) const;
        const CORE::CString& GetSubject( void ) const;
        Int64 GetRotationMode( void ) const;
        const CPrefix& GetPrefix( void ) const;
        Float32 GetBase( EProperty property, UInt32 component ) const;
        void SetBase( EProperty property, UInt32 component, Float32 value );
        Int32 GetCurve( EProperty property, UInt32 component ) const;
        void SetCurve( EProperty property, UInt32 component, Int32 curve );
        bool HasCurves( EProperty property ) const;

        private:

        UInt32 m_node;
        CORE::CString m_subject;
        Int64 m_rotationMode;
        CPrefix m_prefix;
        Float32 m_base[ PROPERTY_COUNT ][ MaxComponents ];
        Int32 m_curves[ PROPERTY_COUNT ][ MaxComponents ];
    };

    class CWeightsTarget
    {
        public:

        explicit CWeightsTarget( UInt32 node );

        UInt32 GetNode( void ) const;
        void AddCurve( const CORE::CString& targetName, Int32 curve );
        UInt32 GetCount( void ) const;
        const CORE::CString& GetName( UInt32 index ) const;
        Int32 GetCurve( UInt32 index ) const;

        private:

        UInt32 m_node;
        CORE::CString::StringVector m_names;
        GUCEF::vector< Int32 > m_curves;
    };

    void MarkUsed( Int32 curve );
    static UInt32 GetComponentCount( EProperty property );
    static bool IsRotation( EKind kind );
    bool CanKeep( const GUCEF::vector< UInt32 >& present, ASSETCONVERTER::TAnimationInterpolation& interpolation ) const;
    void Convert( EKind kind, const CTransformTarget* target, const Float32* raw, UInt32 width, bool isTangent, Float32* out ) const;
    void EmitChannel( ASSETCONVERTER::CAssetAnimation& out, EKind kind, UInt32 node, const CTransformTarget* target, const GUCEF::vector< Int32 >& curveOfComponent, const GUCEF::vector< Float32 >& base, const CORE::CString::StringVector* names );
    void EmitProperty( ASSETCONVERTER::CAssetAnimation& out, const CTransformTarget& target, EProperty property, EKind kind );

    private:

    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_name;
    Float32 m_frameRate;
    CTimeMap m_timeMap;
    GUCEF::vector< CBlendFCurve > m_curves;
    GUCEF::vector< UInt8 > m_used;
    GUCEF::vector< CTransformTarget > m_transformTargets;
    GUCEF::vector< CWeightsTarget > m_weightsTargets;
    Float32 m_first;
    Float32 m_last;
    bool m_isSampled;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCLIPBUILDER_H ? */
