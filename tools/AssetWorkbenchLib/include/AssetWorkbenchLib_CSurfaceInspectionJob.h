/*
 *  AssetWorkbenchLib: the reading and painting of the models of the surface inspection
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

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#include "AssetWorkbenchLib_CIAssetLoadJob.h"
#define ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#endif /* ASSETWORKBENCHLIB_CIASSETLOADJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CINSPECTEDMODEL_H
#include "AssetWorkbenchLib_CInspectedModel.h"
#define ASSETWORKBENCHLIB_CINSPECTEDMODEL_H
#endif /* ASSETWORKBENCHLIB_CINSPECTEDMODEL_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Work of CWorkbenchSurfaceInspection on the thread pool of the loader: reads the source and the result of a conversion, unless they are read
 *  already, and makes of each what the stage shows for a view: one mesh, painted (CSurfacePainter) or with its materials.
 *
 *  A stage that builds models of a scene gets the scene. For one that loads files itself a painted model is written as glTF into a folder.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSurfaceInspectionJob : public CIAssetLoadJob
{
    public:

    enum ESide
    {
        SIDE_SOURCE = 0 ,
        SIDE_RESULT     ,
        SIDE_COUNT
    };

    CSurfaceInspectionJob( void );
    virtual ~CSurfaceInspectionJob() GUCEF_VIRTUAL_OVERRIDE;

    /** A model to read; an empty path leaves the side out. See CInspectedModel::Read() */
    void SetPlace( ESide side, const CORE::CString& vfsPath, const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath );

    /** The model of a side that is read already */
    void SetModel( ESide side, const TInspectedModelPtr& model );

    /** What is shown; the textures of the input are those of the models. Without a wanted density both sides use the median of the result */
    void SetView( CSurfacePainter::EView view, const CSurfacePainter::CInput& input );

    /** For a stage that loads files itself: painted models go into this folder of the VFS as "<name>_<side>.gltf" */
    void SetExport( const CORE::CString& vfsFolder, const CORE::CString& name );

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE;
    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    CSurfacePainter::EView GetView( void ) const;

    /** Without a model for a side that was left out or could not be read */
    const TInspectedModelPtr& GetModel( ESide side ) const;

    /** Whether the side can be shown in the view; the reason when not */
    bool HasShown( ESide side ) const;
    const CORE::CString& GetProblemOfSide( ESide side ) const;

    /** The scene of the side with one mesh */
    const ASSETCONVERTER::CAssetScene& GetShownScene( ESide side ) const;

    /** The file for a stage that loads files itself: the painted glTF, or the model itself in the shaded view */
    const CORE::CString& GetShownFile( ESide side ) const;

    /** The box of the shown scene in its own units */
    const GEOMETRY::CTAxisAlignedBox3D< Float32 >& GetBounds( ESide side ) const;

    const CSurfacePainter::CFacts& GetFacts( ESide side ) const;

    private:

    /** A side of the comparison */
    class CPlace
    {
        public:

        CPlace( void );

        private:

        friend class CSurfaceInspectionJob;

        CORE::CString m_vfsPath;
        CORE::CString m_folder;
        CORE::CString m_assetPath;
        CORE::CString m_file;
        CORE::CString m_problem;
        TInspectedModelPtr m_model;
        ASSETCONVERTER::CAssetScene m_scene;
        GEOMETRY::CTAxisAlignedBox3D< Float32 > m_bounds;
        CSurfacePainter::CFacts m_facts;
        bool m_isShown;
    };

    CSurfaceInspectionJob( const CSurfaceInspectionJob& src );              /**< not implemented */
    CSurfaceInspectionJob& operator=( const CSurfaceInspectionJob& src );   /**< not implemented */

    void MakeShown( CPlace& place, const char* sideName );

    CPlace m_places[ SIDE_COUNT ];
    CSurfacePainter::EView m_view;
    CSurfacePainter::CInput m_input;
    CORE::CString m_exportFolder;
    CORE::CString m_exportName;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H ? */
