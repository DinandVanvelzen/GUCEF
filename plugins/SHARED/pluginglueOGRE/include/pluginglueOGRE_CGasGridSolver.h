/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#define GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SFX_CGASDEFINITION_H
#include "gucefSFX_CGasDefinition.h"
#define GUCEF_SFX_CGASDEFINITION_H
#endif /* GUCEF_SFX_CGASDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#include "pluginglueOGRE_CGasGrid.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The stages of a step, for switching them off one by one */
enum EGasStage
{
    GASSTAGE_SOURCES = 0        ,
    GASSTAGE_FORCES             ,
    GASSTAGE_ADVECTVELOCITY     ,
    GASSTAGE_PROJECT            ,
    GASSTAGE_ADVECTSCALARS      ,
    GASSTAGE_DISSIPATE          ,

    GASSTAGE_COUNT
};
typedef enum EGasStage TGasStage;

/** Gas put into the grid at a position: the amounts are added as given (the caller scales them by the time step) */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP SGasSplat
{
    public:

    Float32 position[ 3 ];          /**< metres from the minimum corner of the grid */
    Float32 density;
    Float32 temperature;
    Float32 velocity[ 3 ];          /**< metres per second */
    UInt32 cellsDensity;            /**< radius of the splat in cells, per quantity; 0: that quantity is not added */
    UInt32 cellsTemperature;
    UInt32 cellsVelocity;
    bool falloff;                   /**< the weight is ( 1 - r / R )^2 instead of 1 inside the radius */
    SGasSplat( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Steps the gas of a SFX::CGasDefinition on the CPU: the model in the documentation of SFX::CGasDefinition, on a MAC grid.
 *  The result is the same for the same input on every platform: the solver is single threaded and holds no random state.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CGasGridSolver
{
    public:

    typedef GUCEF::vector< SGasSplat > TSplatVector;

    CGasGridSolver( void );

    /**
     *  Takes the definition and makes the grid, all zero. The cells are cubic: the longest axis gets
     *  min( definition.resolutionMaxAxis, maxCellsPerAxis ) cells, the others as many as fit the extents. Returns the
     *  cells that were made along the longest axis; the time is 0 again.
     */
    UInt32 Reset( const SFX::CGasDefinition& definition, UInt32 maxCellsPerAxis );

    /**
     *  One step of 'dt' seconds (already scaled by the time policy of the definition; see SFX::CGasDefinition::GetTimeStep()).
     *  The sources of the definition that are spheres act in the step with the solver time: startTime and duration are
     *  in the seconds that the steps add up to. The splats are added as given.
     */
    void Step( Float32 dt, const TSplatVector& splats );

    const CGasGrid& GetGrid( void ) const { return m_grid; }
    CGasGrid& GetGrid( void ) { return m_grid; }
    const SFX::CGasDefinition& GetDefinition( void ) const { return m_definition; }
    Float32 GetTime( void ) const { return m_time; }

    /** Switches a stage on or off (all are on after Reset()); for tests and for debugging */
    void SetStageEnabled( TGasStage stage, bool enabled );

    /**
     *  The transmittance of the light through the gas: for each cell of a grid of lightingResMult times the resolution of
     *  the gas, exp( -shadowDensity * sum of the density along a march of at most 'maxSteps' cells towards the light ),
     *  as a byte 0..255. 'direction' points from the volume toward the light. w, h and d are the size of the result.
     */
    void BakeLighting( const Float32 direction[ 3 ], Float32 shadowDensity, UInt32 maxSteps, GUCEF::vector< UInt8 >& transmittance,
                       UInt32& w, UInt32& h, UInt32& d ) const;

    // the parts of the projection, public for the tests

    /** Fills the divergence of the cells from the velocity */
    void ComputeDivergence( void );

    /** 'sweeps' weighted Jacobi sweeps of the pressure against the divergence field */
    void RelaxPressure( UInt32 sweeps, Float32 relaxation );

    /** Subtracts the gradient of the pressure from the velocity */
    void ApplyPressureGradient( void );

    /** The root mean square of the residual of the pressure equation of the divergence field */
    Float32 ComputePressureResidual( void ) const;

    /** Sets the velocity of the faces of the closed boundaries to zero */
    void EnforceClosedBoundaries( void );

    private:

    void ApplySpheres( Float32 dt );
    void ApplySplat( const SGasSplat& splat );
    void ApplyForces( Float32 dt );
    void AdvectVelocity( Float32 dt );
    void Project( void );
    void AdvectScalars( Float32 dt );
    void Dissipate( Float32 dt );

    CGasGrid m_grid;
    SFX::CGasDefinition m_definition;
    Float32 m_time;
    bool m_stage[ GASSTAGE_COUNT ];
    CGasGrid::TFieldVector m_scratch;
    CGasGrid::TFieldVector m_scratchU;
    CGasGrid::TFieldVector m_scratchV;
    CGasGrid::TFieldVector m_scratchW;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H ? */
