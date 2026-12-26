/*
 *  AssetConverterLib: how much the detail of each place of a mesh matters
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

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CSURFACEPART_H
#include "AssetConverterLib_CSurfacePart.h"
#define ASSETCONVERTERLIB_CSURFACEPART_H
#endif /* ASSETCONVERTERLIB_CSURFACEPART_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {
/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetScene;
class CAssetSubMesh;
class CConversionReport;

/**
 *  How much the detail of each vertex of a mesh matters, from the named parts of the model: the rule "SurfaceImportance" of its settings, which a pack project makes from the parts of the
 *  item. A reduction keeps the vertices above 1 longer (CMeshSimplifyGuide), and a new texture layout gives a triangle its importance times the texels per length, but no less than LeastDensity.
 *
 *  Everything starts at 1. The parts apply in their order, so a later one can change a place of an earlier one; one for a joint counts by the weight of the joint.
 *  Without a list of parts what follows a joint called head or hand gets DefaultImportance, as "Head", "LeftHand" or "hand_r"; an empty list turns that off.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceImportance
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt8 > TFlagVector;

    static const CORE::CString SettingsName;    /**< "SurfaceImportance" */
    static const CORE::CString SettingParts;    /**< "parts" */
    static const Float32 DefaultImportance;     /**< 1.5 */
    static const Float32 LeastDensity;          /**< 0.25 */

    /**
     *  @param mesh the index of the mesh in the scene, which has to stay alive as long as this is used
     *  @param usesNames whether the joints that are important by their name count
     */
    CSurfaceImportance( const CAssetScene& scene, UInt32 mesh, const CSurfacePart::TPartVector& parts, bool usesNames );

    ~CSurfaceImportance();

    /** Whether everything has the importance 1 for certain */
    bool IsEven( void ) const;

    /**
     *  @param number that of the submesh in the mesh
     *  @param subMesh the submesh, or what a reduction left of it
     *  @param values receives the importance per vertex
     */
    void GetVertexValues( UInt32 number, const CAssetSubMesh& subMesh, TFloatVector& values ) const;

    /** Sets the flags of the vertices above 1, and leaves the others. 'flags' gets the size of the vertices */
    void MarkVertices( UInt32 number, const CAssetSubMesh& subMesh, TFlagVector& flags ) const;

    /** The factors for the texels per length: per triangle the average of its corners, no less than LeastDensity */
    void GetTriangleDensities( UInt32 number, const CAssetSubMesh& subMesh, TFloatVector& densities ) const;

    /**
     *  The parts of the settings of the scene.
     *  @param usesNames receives whether the settings have no list
     *  @return false, with the problem and without parts, for a value that is not allowed
     */
    static bool ReadParts( const CAssetScene& scene, CSurfacePart::TPartVector& parts, bool& usesNames, CORE::CString& problem );

    /** Reports parts that cannot be read as an error, and names that the scene does not have as a warning; false for an error */
    static bool CheckParts( const CAssetScene& scene, const CORE::CString& reportSource, CConversionReport& report );

    /** Whether the scene has something with the name of the part */
    static bool HasPart( const CAssetScene& scene, const CSurfacePart& part );

    /** Whether a word in the name of a joint ends with "head" or "hand" */
    static bool IsImportantByName( const CORE::CString& jointName );

    private:

    /** A part that has to do with the mesh */
    class ASSETCONVERTERLIB_PUBLIC_CPP CRule
    {
        public:

        CSurfacePart part;
        GUCEF::vector< bool > isJoint;  /**< for a joint: per joint of the skin whether the rule is for it */

        CRule( void );
    };

    typedef GUCEF::vector< CRule > TRuleVector;

    CSurfaceImportance( const CSurfaceImportance& src );              /**< not implemented */
    CSurfaceImportance& operator=( const CSurfaceImportance& src );   /**< not implemented */

    void AddJoints( const CSurfacePart& part, bool isByName );

    const CAssetScene& m_scene;
    UInt32 m_mesh;
    TRuleVector m_rules;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */
