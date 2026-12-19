/*
 *  assetpluginUNREAL: turns the cloth collections of Chaos outfit and cloth assets into garments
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H
#include "assetpluginUNREAL_CUnrealChaosClothReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHAOSCLOTHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H
#include "assetpluginUNREAL_CUnrealSkeletalMesh.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H ? */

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
 *  Turns a piece of a Chaos outfit (or a cloth asset) into a garment in the form of a skeletal mesh, so the character
 *  assembler skins it onto the body like a garment of its own package: one LOD per cloth collection of the piece, one
 *  section per render pattern that has faces (vertices RenderVerticesStart..End, faces RenderFacesStart..End, both
 *  inclusive, -1 for none), the material slot of the pattern material (RenderMaterialPathName or
 *  RenderMaterialSoftObjectPathName) among the materials of the asset, positions, normals and tangents, every UV channel
 *  of the vertex (up to MaxUvSets), the colour, and every bone influence (up to MaxInfluences; the weights in 16 bits,
 *  65535 being one, the remainder of the rounding on the largest so each vertex sums to one). The bones are those of
 *  the asset's reference skeleton, which is the skeleton of the garment.
 *
 *  A collection with a simulation mesh (SimVertices3D) also becomes a cloth of the scene (AddCloth): the simulation
 *  vertices with their skinning, the 3D faces, the 2D pattern, the tethers, every float attribute of SimVertices3D that
 *  is not one of the collection's own as a weight map, and the simulation properties of the group Property (Key,
 *  LowValue, HighValue, StringValue, Flags) whose meaning the solver of the engine shares, by the solver's names; the
 *  other properties stay in the extras of the cloth and are reported by name.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealOutfitConverter
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    class CResizeField;

    /** The largest distance, in centimetres, between a render vertex and the simulation vertex that renders it directly */
    static const Float32 DirectMappingTolerance;

    /** The group of the simulation properties in a cloth collection */
    static const char* PropertyGroupName;

    /**
     *  @param notes receives facts the caller reports (simulation data that is present, counts)
     *  @return false with the reason in 'error' when the piece has no render data or its data is inconsistent
     */
    static bool ToGarment( const CUnrealChaosClothReader& outfit, UInt32 piece, CUnrealSkeletalMesh& garment, CORE::CString::StringVector& notes, CORE::CString& error );

    /** The number of simulation vertices of the cloth collection (the size of the group SimVertices3D) */
    static UInt32 GetSimVertexCount( const CUnrealManagedArrayCollection& collection );

    /** The object path of the physics asset that the collection names (Lods.PhysicsAssetPathName or PhysicsAssetSoftObjectPathName), empty for none */
    static CORE::CString GetPhysicsAssetPath( const CUnrealManagedArrayCollection& collection );

    /**
     *  Adds the cloth of a LOD of the piece to the scene (CAssetCloth, source Chaos, centimetres and the axes of the engine
     *  like the garment). The render vertices of the garment LOD are mapped directly when each has a simulation vertex
     *  within DirectMappingTolerance, else each is mapped onto its nearest simulation triangle (barycentrics and the
     *  distance along the interpolated normal that give the vertex back in the reference pose).
     *  @param meshIndex the scene mesh of the LOD: the garment of ToGarment() as the skeletal mesh converter adds it, one
     *         submesh per render pattern with faces
     *  @param skinIndex the skin of the garment; the bones of the simulation vertices are its joints by name
     *  @param colliderNodes the nodes with the colliders the cloth collides with (from the physics asset of the LOD)
     *  @param assembly the assembly that put the garment on a body, null for a garment on its own skeleton: when it moved
     *         the render vertices into the shared bind pose, the simulation vertices move the same way
     *  @param clothIndex receives the index of the cloth in the scene, -1 when the LOD has no simulation mesh
     *  @param resize the resizing of the outfit to the body of the character, null for none: the render and simulation vertices
     *         are moved by it before they are mapped onto each other (the garment of the scene was made with the same field)
     *  @return false, with the reason in the report, when the simulation data is inconsistent or cannot be mapped
     */
    static bool AddCloth( const CUnrealChaosClothReader& outfit                        ,
                          UInt32 piece                                                 ,
                          UInt32 lod                                                   ,
                          UInt32 meshIndex                                             ,
                          UInt32 skinIndex                                             ,
                          const TUInt32Vector& colliderNodes                           ,
                          const CUnrealCharacterAssembler::SResult* assembly           ,
                          ASSETCONVERTER::CAssetScene& scene                           ,
                          ASSETCONVERTER::CConversionReport& report                    ,
                          Int32& clothIndex                                            ,
                          const CResizeField* resize = GUCEF_NULL                      );

    /** The group of the body parts in the outfit collection: per part the RBF that fits the outfit to another body */
    static const char* BodyPartGroupName;

    /** The constant c of the kernel phi( r ) = sqrt( r^2 + c^2 ) of the resizing RBF, in centimetres */
    static const Float64 ResizeKernelConstant;

    /** The number of body parts in the outfit collection */
    static UInt32 GetBodyPartCount( const CUnrealManagedArrayCollection& outfitCollection );

    /**
     *  The displacement field of the resizing RBF of a body part, for one target body. The N samples s_i are vertices of
     *  the body the outfit was made on (by index); their displacement d_i = target( index_i ) - s_i gives the coefficients
     *  c = W x [ d; 0 0 0 0 ] with W the (N+4)x(N+4) inverse of the interpolation matrix of the part. A position v moves by
     *  sum_i c_i phi( |v - s_i| ) + c_N + c_N+1 x + c_N+2 y + c_N+3 z.
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CResizeField
    {
        public:

        CResizeField( void );

        /**
         *  @param targetBodyPositions x, y, z per vertex of the target body, in the frame of the outfit
         *  @return false with the reason in 'error' when the part is inconsistent or the target body has another topology
         */
        bool Prepare( const CUnrealManagedArrayCollection& outfitCollection, UInt32 bodyPart, const TFloatVector& targetBodyPositions, CORE::CString& error );

        /** The largest distance, in centimetres, that a sample moves: 0 when the target body is the body the outfit was made on */
        Float64 GetLargestSampleDisplacement( void ) const;

        /** The number of samples of the part */
        UInt32 GetSampleCount( void ) const;

        /** The displacement of a position; 'jacobian' (row major 3x3, null for none) receives the derivative of the displacement by the position */
        void Evaluate( const Float64* position, Float64* move, Float64* jacobian ) const;

        /** Moves one vertex in place: its position, and when given its normal (inverse transpose of the deformation gradient) and its two tangents (the gradient itself), each back to unit length */
        void MoveVertex( Float32* position, Float32* normal, Float32* tangentU, Float32* tangentV ) const;

        /** Moves x, y, z triples in place */
        void MovePositions( TFloatVector& positions ) const;

        /**
         *  Moves positions in place and turns their normals (inverse transpose of the deformation gradient) and tangents (the
         *  gradient itself) with them, each back to unit length. A direction array is empty or has the size of the positions.
         */
        void MoveVertices( TFloatVector& positions, TFloatVector& normals, TFloatVector& tangents ) const;

        private:

        UInt32 m_samples;
        GUCEF::vector< Float64 > m_rest;            /**< x, y, z per sample */
        GUCEF::vector< Float64 > m_coefficients;    /**< x, y, z per sample, then the 4 affine rows */
        Float64 m_largest;
    };

    /**
     *  Moves positions from the body the outfit was made on to another body with the RBF of a body part (CResizeField).
     *  @param targetBodyPositions x, y, z per vertex of the target body, in the frame of the outfit
     *  @param positions x, y, z per position, in the frame of the outfit; moved in place
     *  @return false with the reason in 'error' when the part is inconsistent or the target body has another topology
     */
    static bool ResizeToBody( const CUnrealManagedArrayCollection& outfitCollection ,
                              UInt32 bodyPart                                      ,
                              const TFloatVector& targetBodyPositions              ,
                              TFloatVector& positions                              ,
                              CORE::CString& error                                 );

    /**
     *  Whether the cloth collection asks for resizing by custom regions (a RenderCustomResizingBlend or
     *  SimCustomResizingBlend that is not 0) which ResizeToBody() does not do
     */
    static bool HasCustomResizing( const CUnrealManagedArrayCollection& collection );

    private:

    static bool ToLod( const CUnrealManagedArrayCollection& collection, const CUnrealChaosClothReader& outfit, CUnrealSkeletalMesh& garment, CUnrealSkeletalMesh::SLod& lod, UInt32& largestInfluences, CORE::CString& error );

    CUnrealOutfitConverter( void );     /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H ? */
