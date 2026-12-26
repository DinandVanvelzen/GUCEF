/*
 *  assetcookerOGRECOMMON: the levels of detail that the simplifier of the asset converter makes of a mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#include "AssetConverterLib_CMeshSimplifyLevel.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H
#include "assetcookerOGRECOMMON_CIReducibleMesh.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIREDUCIBLEMESH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#include "assetcookerOGRECOMMON_CLodGeneratorSettings.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The generated levels of detail of a mesh, made by ASSETCONVERTER::CMeshSimplifier instead of the generator of an engine. No header of
 *  an engine is used: a cooker takes the mesh (GetMesh()), which can have more vertices than the source behind those of the source, and per
 *  submesh the triangles of every level (GetLevels()).
 *
 *  A level that has weights of its own (CLodReductionLevel::GetWeights()) is reduced with these over those of the settings.
 *
 *  A reduction is taken as a part of the triangles. A level that has no fewer triangles than the one before is left out.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSimplifiedLevels : public CIReducibleMesh
{
    public:

    typedef GUCEF::vector< TUInt32Vector > TIndicesVector;

    /**
     *  @param mesh the mesh as it is cooked, copied
     *  @param reportSource the name of the cooker in the report
     *  @param subject the name of the mesh in the report
     */
    CSimplifiedLevels( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& mesh, const CLodGeneratorSettings& settings,
                       const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report );

    virtual ~CSimplifiedLevels();

    /** Makes the levels of a reduction table, without those that save too little (CLodGeneratorSettings::SelectLevels()); the number of levels */
    UInt32 MakeTable( const CLodTable::TLevelVector& levels, Float32 lodBias );

    /**
     *  Makes the levels that a source describes (CLodReductionPlan); the number of levels
     *  @param unitsToCentimetres the number of centimetres in one unit of the mesh
     *  @param levels receives the table of the levels
     */
    UInt32 MakeGenerated( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, Float32 unitsToCentimetres, Float32 lodBias, CLodTable::TLevelVector& levels );

    /** The mesh with the vertices of all levels and the triangles of the source */
    const ASSETCONVERTER::CAssetMesh& GetMesh( void ) const;

    /** Per submesh the triangles of every level behind the first; a level without triangles of a submesh has one without a surface */
    const GUCEF::vector< TIndicesVector >& GetLevels( void ) const;

    /** The strategy values of the levels behind the first */
    const TFloatVector& GetValues( void ) const;

    virtual bool GenerateLevels( const CLodReductionPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetStrategyValues( TFloatVector& values ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CollectLevel( UInt32 level, TFloatVector& positions, TUInt32Vector& indices ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UsesWeights( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef std::pair< UInt32, UInt32 > TMadeKey;   /**< the simplifier, and the number of triangles that was asked for */
    typedef GUCEF::vector< TMadeKey > TMadeKeyVector;
    typedef GUCEF::map< TMadeKey, ASSETCONVERTER::CMeshSimplifyLevel > TMadeLevelMap;
    typedef GUCEF::vector< ASSETCONVERTER::CMeshSimplifyWeights > TWeightsVector;

    CSimplifiedLevels( const CSimplifiedLevels& src );              /**< not implemented */
    CSimplifiedLevels& operator=( const CSimplifiedLevels& src );   /**< not implemented */

    void DeleteSimplifiers( void );

    /** A simplifier for each of the weights, on the mesh without the vertices of levels */
    void StartSimplifiers( void );

    /** Has a simplifier for each of 'weights'; levels made with others are gone */
    void UseWeights( const TWeightsVector& weights );

    /** The level of a simplifier and a number of triangles, made once */
    const ASSETCONVERTER::CMeshSimplifyLevel& GetMade( const TMadeKey& key );

    UInt32 ToTarget( Float32 reduction ) const;

    /** Takes the levels in use into GetMesh() and GetLevels(), and reports them */
    UInt32 Finish( void );

    const ASSETCONVERTER::CAssetScene& m_scene;
    const CLodGeneratorSettings m_settings;
    const CORE::CString m_reportSource;
    const CORE::CString m_subject;
    ASSETCONVERTER::CConversionReport& m_report;
    ASSETCONVERTER::CAssetMesh m_source;
    ASSETCONVERTER::CAssetMesh m_mesh;
    TWeightsVector m_weights;           /**< per simplifier what it weighs otherwise than the settings */
    GUCEF::vector< ASSETCONVERTER::CMeshSimplifier* > m_simplifiers;
    TMadeLevelMap m_made;
    TMadeKeyVector m_targets;           /**< of the levels in use */
    TFloatVector m_values;
    GUCEF::vector< TIndicesVector > m_levels;
    UInt32 m_triangles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H ? */
