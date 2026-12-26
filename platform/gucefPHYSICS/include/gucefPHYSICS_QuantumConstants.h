/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_QUANTUMCONSTANTS_H
#define GUCEF_PHYSICS_QUANTUMCONSTANTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_ASTROCONSTANTS_H
#include "gucefPHYSICS_AstroConstants.h"
#define GUCEF_PHYSICS_ASTROCONSTANTS_H
#endif /* GUCEF_PHYSICS_ASTROCONSTANTS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EParticleId
{
    PARTICLE_ELECTRON          = 0 ,
    PARTICLE_POSITRON              ,
    PARTICLE_PROTON                ,
    PARTICLE_ANTIPROTON            ,
    PARTICLE_NEUTRON               ,
    PARTICLE_PHOTON                ,
    PARTICLE_MUON                  ,
    PARTICLE_PION_CHARGED          ,
    PARTICLE_PION_NEUTRAL          ,
    PARTICLE_DEUTERON              ,
    PARTICLE_TRITON                ,
    PARTICLE_ALPHA                 ,
    PARTICLE_ELECTRON_NEUTRINO     ,
    PARTICLE_HIGGS
};
typedef enum EParticleId TParticleId;

// GUCEF_STRUCT_JUSTIFIED: POD catalog entry for a fundamental or composite sub-atomic particle
struct SParticleSpec
{
    TParticleId id;
    Float64 massKg;
    Float64 restEnergyMeV;
    Float64 chargeCoulombs;
    Float64 chargeInE;
    Float64 spinHBar;
    Float64 meanLifetimeS;   /* <= 0 denotes stable */
    Int32 baryonNumber;
    Int32 leptonNumber;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  CODATA 2018/2022 quantum, atomic, nuclear, electromagnetic, and Planck-scale constants
 *  plus energy unit conversions. Static inline accessors are C++98-safe and ODR-clean.
 */
class CQuantumConstants
{
    public:

    static GUCEF_PHYSICS_FORCE_INLINE Float64 ElementaryCharge( void )          { return 1.602176634e-19; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ReducedPlanckHBar( void )         { return 1.0545718176461565e-34; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 VacuumPermittivity( void )        { return 8.8541878128e-12; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 VacuumPermeability( void )        { return 1.25663706212e-6; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 CoulombConstantK( void )          { return 8.9875517923e9; }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 FineStructureAlpha( void )        { return 7.2973525693e-3; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 BohrRadiusM( void )               { return 5.29177210903e-11; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 RydbergConstantM1( void )         { return 10973731.568160; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 RydbergEnergyEV( void )           { return 13.605693122994; }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 ElectronMassKg( void )            { return 9.1093837015e-31; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ProtonMassKg( void )              { return 1.67262192369e-27; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 NeutronMassKg( void )             { return 1.67492749804e-27; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MuonMassKg( void )                { return 1.883531627e-28; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 AtomicMassUnitKg( void )          { return 1.66053906660e-27; }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 ElectronRestEnergyMeV( void )     { return 0.51099895000; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ProtonRestEnergyMeV( void )       { return 938.27208816; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 NeutronRestEnergyMeV( void )      { return 939.56542052; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 AtomicMassUnitMeV( void )         { return 931.49410242; }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 BohrMagnetonJT( void )            { return 9.2740100783e-24; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 NuclearMagnetonJT( void )         { return 5.0507837461e-27; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ElectronComptonWavelengthM( void ){ return 2.42631023867e-12; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ClassicalElectronRadiusM( void )  { return 2.8179403262e-15; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ThomsonCrossSectionM2( void )     { return 6.6524587321e-29; }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 AvogadroNA( void )                { return 6.02214076e23; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 BecquerelPerCurie( void )         { return 3.7e10; }

    /* Planck natural units */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 PlanckLengthM( void )             { return 1.616255e-35; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 PlanckTimeS( void )               { return 5.391247e-44; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 PlanckMassKg( void )              { return 2.176434e-8; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 PlanckTempK( void )               { return 1.416784e32; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 PlanckEnergyJ( void )             { return 1.9561e9; }

    /* Energy & temperature conversions */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ElectronVoltToJoule( Float64 ev ) { return ev * ElementaryCharge(); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 JouleToElectronVolt( Float64 j )  { return j / ElementaryCharge(); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MeVToJoule( Float64 mev )         { return mev * 1.0e6 * ElementaryCharge(); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 JouleToMeV( Float64 j )           { return j / ( 1.0e6 * ElementaryCharge() ); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ElectronVoltToKelvin( Float64 ev ){ return ElectronVoltToJoule( ev ) / CAstroConstants::BoltzmannK(); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 KelvinToElectronVolt( Float64 k ) { return JouleToElectronVolt( k * CAstroConstants::BoltzmannK() ); }
};

/*-------------------------------------------------------------------------*/

/**
 *  Lookup catalog of common fundamental and composite sub-atomic particles.
 */
class CParticleCatalog
{
    public:

    static GUCEF_PHYSICS_FORCE_INLINE SParticleSpec GetParticle( TParticleId id )
    {
        const Float64 e = CQuantumConstants::ElementaryCharge();
        SParticleSpec p;
        p.id = id;
        p.massKg = 0.0;
        p.restEnergyMeV = 0.0;
        p.chargeCoulombs = 0.0;
        p.chargeInE = 0.0;
        p.spinHBar = 0.0;
        p.meanLifetimeS = -1.0;
        p.baryonNumber = 0;
        p.leptonNumber = 0;

        switch ( id )
        {
            case PARTICLE_ELECTRON:
                p.massKg = CQuantumConstants::ElectronMassKg();
                p.restEnergyMeV = CQuantumConstants::ElectronRestEnergyMeV();
                p.chargeInE = -1.0;
                p.chargeCoulombs = -e;
                p.spinHBar = 0.5;
                p.leptonNumber = 1;
                break;

            case PARTICLE_POSITRON:
                p.massKg = CQuantumConstants::ElectronMassKg();
                p.restEnergyMeV = CQuantumConstants::ElectronRestEnergyMeV();
                p.chargeInE = 1.0;
                p.chargeCoulombs = e;
                p.spinHBar = 0.5;
                p.leptonNumber = -1;
                break;

            case PARTICLE_PROTON:
                p.massKg = CQuantumConstants::ProtonMassKg();
                p.restEnergyMeV = CQuantumConstants::ProtonRestEnergyMeV();
                p.chargeInE = 1.0;
                p.chargeCoulombs = e;
                p.spinHBar = 0.5;
                p.baryonNumber = 1;
                break;

            case PARTICLE_ANTIPROTON:
                p.massKg = CQuantumConstants::ProtonMassKg();
                p.restEnergyMeV = CQuantumConstants::ProtonRestEnergyMeV();
                p.chargeInE = -1.0;
                p.chargeCoulombs = -e;
                p.spinHBar = 0.5;
                p.baryonNumber = -1;
                break;

            case PARTICLE_NEUTRON:
                p.massKg = CQuantumConstants::NeutronMassKg();
                p.restEnergyMeV = CQuantumConstants::NeutronRestEnergyMeV();
                p.spinHBar = 0.5;
                p.meanLifetimeS = 878.4;
                p.baryonNumber = 1;
                break;

            case PARTICLE_PHOTON:
                p.spinHBar = 1.0;
                break;

            case PARTICLE_MUON:
                p.massKg = CQuantumConstants::MuonMassKg();
                p.restEnergyMeV = 105.6583755;
                p.chargeInE = -1.0;
                p.chargeCoulombs = -e;
                p.spinHBar = 0.5;
                p.meanLifetimeS = 2.1969811e-6;
                p.leptonNumber = 1;
                break;

            case PARTICLE_PION_CHARGED:
                p.massKg = 2.48806e-28;
                p.restEnergyMeV = 139.57039;
                p.chargeInE = 1.0;
                p.chargeCoulombs = e;
                p.spinHBar = 0.0;
                p.meanLifetimeS = 2.6033e-8;
                break;

            case PARTICLE_PION_NEUTRAL:
                p.massKg = 2.40618e-28;
                p.restEnergyMeV = 134.9768;
                p.spinHBar = 0.0;
                p.meanLifetimeS = 8.43e-17;
                break;

            case PARTICLE_DEUTERON:
                p.massKg = 3.3435837724e-27;
                p.restEnergyMeV = 1875.61294257;
                p.chargeInE = 1.0;
                p.chargeCoulombs = e;
                p.spinHBar = 1.0;
                p.baryonNumber = 2;
                break;

            case PARTICLE_TRITON:
                p.massKg = 5.0073567446e-27;
                p.restEnergyMeV = 2808.92113298;
                p.chargeInE = 1.0;
                p.chargeCoulombs = e;
                p.spinHBar = 0.5;
                p.meanLifetimeS = 5.605e8;
                p.baryonNumber = 3;
                break;

            case PARTICLE_ALPHA:
                p.massKg = 6.6446573357e-27;
                p.restEnergyMeV = 3727.3794066;
                p.chargeInE = 2.0;
                p.chargeCoulombs = 2.0 * e;
                p.spinHBar = 0.0;
                p.baryonNumber = 4;
                break;

            case PARTICLE_ELECTRON_NEUTRINO:
                p.spinHBar = 0.5;
                p.leptonNumber = 1;
                break;

            case PARTICLE_HIGGS:
                p.massKg = 2.230e-25;
                p.restEnergyMeV = 125100.0;
                p.spinHBar = 0.0;
                p.meanLifetimeS = 1.56e-22;
                break;

            default:
                break;
        }
        return p;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_QUANTUMCONSTANTS_H ? */
