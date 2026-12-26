/*
 *  assetpluginUNREAL: fits a Chaos outfit to the body of the character that wears it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#include "assetpluginUNREAL_CUnrealOutfitConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H ? */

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
 *  Decides whether the garments of an outfit are resized to the body of the character and does it. The outfit stores per
 *  body part the RBF that fits it to another body of the same topology (CUnrealOutfitConverter::CResizeField). The part
 *  is the one that names the assembled body (else the first), the target positions are the vertices of LOD 0 of the body
 *  in the frame of the outfit (the reference pose of the skeleton of the outfit). A target body that equals the body the
 *  outfit was made on leaves the garment as it is.
 *
 *  Refused by name: an outfit with a custom resizing blend (RenderCustomResizingBlend, SimCustomResizingBlend other than
 *  0) resizes some regions by the engine's own custom regions, which are not converted; its garment stays as it is.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealOutfitResizer
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    /** The group of the measurements in the outfit collection: Name and per body size a float attribute of that name */
    static const char* MeasurementGroupName;

    /** The distance, in centimetres, up to which the target body is the body the outfit was made on */
    static const Float64 SameBodyTolerance;

    /** What was decided for one outfit and one body */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPlan
    {
        public:

        UInt32 bodyPart;                    /**< the body part whose RBF is used */
        CORE::CString sourceBody;           /**< the skeletal mesh the body part names: the body the outfit was made on */
        bool partNamesBody;                 /**< the body part names the assembled body */
        bool resize;                        /**< the garments are moved, false when the body is the one the outfit was made on */
        Float64 largestDisplacement;        /**< of the samples, centimetres */
        UInt32 sampleCount;

        SPlan( void );
    };

    /**
     *  @param body the skeletal mesh of the body of the character, LOD 0 is the target
     *  @param hasCustomResizing see CUnrealOutfitConverter::HasCustomResizing, of every collection of the outfit
     *  @param field receives the field of the chosen part when plan.resize
     *  @return false with the reason in 'refusal' when the outfit cannot be resized to the body (no resizing data, custom resizing
     *          regions, another topology); true with plan.resize false for a body that is the body of the outfit
     */
    static bool Prepare( const CUnrealManagedArrayCollection& outfitCollection ,
                         bool hasCustomResizing                                ,
                         const CUnrealSkeletalMesh& body                       ,
                         const CUnrealReferenceSkeleton& outfitSkeleton        ,
                         CUnrealOutfitConverter::CResizeField& field           ,
                         SPlan& plan                                           ,
                         CORE::CString& refusal                                );

    /** The body part whose skeletal mesh name matches the name of the body (by the end of the names); the first part when none does */
    static UInt32 ChoosePart( const CUnrealManagedArrayCollection& outfitCollection, const CORE::CString& bodyName, CORE::CString& sourceBody, bool& partNamesBody );

    /**
     *  The positions of the vertices of a LOD of the body (x, y, z, the sections one after the other) in the frame of
     *  another skeleton: each vertex moves by the blend of OtherWorld * BodyWorld^-1 of its joints, by joint name, a
     *  joint the other skeleton lacks does not move it. Skeletons with the same bind pose leave the positions as they are.
     */
    static void GetBodyPositionsInFrame( const CUnrealSkeletalMesh& body, UInt32 lod, const CUnrealReferenceSkeleton& frame, TFloatVector& positions );

    /** Moves the vertices of every LOD of a garment (positions, normals, tangents) by the field */
    static void ResizeGarment( const CUnrealOutfitConverter::CResizeField& field, CUnrealSkeletalMesh& garment );

    /** Writes the measurements of the outfit collection, per body size the value of every measurement, as children of 'node' */
    static void DescribeMeasurements( const CUnrealManagedArrayCollection& outfitCollection, CORE::CDataNode& node );

    private:

    CUnrealOutfitResizer( void );     /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H ? */
