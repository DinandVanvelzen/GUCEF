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

#ifndef GUCEF_PHYSICS_CQUANTUMCIRCUIT_H
#define GUCEF_PHYSICS_CQUANTUMCIRCUIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Full statevector multi-qubit quantum circuit simulator (up to 16 qubits = 65536 amplitudes).
 *  Supports universal single-qubit and multi-qubit gates, QFT / Inverse QFT, reduced-density
 *  purity, von Neumann entanglement entropy, expectation values, and projective measurement.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CQuantumCircuit
{
    public:

    static const UInt32 MaxQubits = 16U;

    explicit CQuantumCircuit( UInt32 numQubits = 1U );
    ~CQuantumCircuit();

    bool   Reset( UInt32 numQubits );
    UInt32 GetQubitCount( void ) const { return m_numQubits; }
    UInt32 GetStateCount( void ) const { return m_stateCount; }

    bool   GetAmplitude( UInt32 basisIndex, Float64& outRe, Float64& outIm ) const;
    bool   SetBasisState( UInt32 basisIndex );

    /* Single-qubit gates */
    void   ApplyH( UInt32 target );
    void   ApplyX( UInt32 target );
    void   ApplyY( UInt32 target );
    void   ApplyZ( UInt32 target );
    void   ApplyS( UInt32 target );
    void   ApplyT( UInt32 target );
    void   ApplyRx( UInt32 target, Float64 thetaRad );
    void   ApplyRy( UInt32 target, Float64 thetaRad );
    void   ApplyRz( UInt32 target, Float64 thetaRad );
    void   ApplyPhase( UInt32 target, Float64 phiRad );

    /* Multi-qubit gates */
    void   ApplyCNOT( UInt32 control, UInt32 target );
    void   ApplyCZ( UInt32 control, UInt32 target );
    void   ApplySWAP( UInt32 q1, UInt32 q2 );
    void   ApplyCPhase( UInt32 control, UInt32 target, Float64 phiRad );
    void   ApplyToffoli( UInt32 control1, UInt32 control2, UInt32 target );

    /* Algorithms */
    void   ApplyQFT( void );
    void   ApplyInverseQFT( void );

    /* Diagnostics & measurement */
    Float64 GetBasisProbability( UInt32 basisIndex ) const;
    Float64 GetQubitProbabilityOne( UInt32 qubit ) const;
    Float64 ComputeExpectationZ( UInt32 qubit ) const;
    Float64 ComputeNormSquared( void ) const;
    Float64 ComputeReducedDensityPurity( UInt32 qubit ) const;
    Float64 ComputeEntanglementEntropyBits( UInt32 qubit ) const;
    UInt32  MeasureQubit( UInt32 qubit, Float64 randomUnit01 );

    private:

    void   ApplySingleQubitMatrix( UInt32 target, Float64 m00Re, Float64 m00Im, Float64 m01Re, Float64 m01Im, Float64 m10Re, Float64 m10Im, Float64 m11Re, Float64 m11Im );
    void   ComputeReducedDensityMatrix( UInt32 qubit, Float64& rho00, Float64& rho11, Float64& rho01Re, Float64& rho01Im ) const;

    UInt32 m_numQubits;
    UInt32 m_stateCount;
    GUCEF::vector< Float64 > m_re;
    GUCEF::vector< Float64 > m_im;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CQUANTUMCIRCUIT_H ? */
