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

#ifndef GUCEF_ANIMATION_CRIGLOGICINSTANCE_H
#define GUCEF_ANIMATION_CRIGLOGICINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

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
 *  The control values and outputs of one face of a CRigLogicDefinition. Bind() sizes everything; after that no call
 *  allocates, so the evaluation is realtime-safe. One owner thread at a time.
 *
 *  The controls come from two sources, the last one set wins: SetGuiControl() makes Evaluate() map the GUI controls
 *  to the raw controls first (the table of the definition); SetRawControl() sets the raw controls directly and
 *  Evaluate() leaves them as they are.
 *
 *  Evaluate( lod ) computes, from the raw controls: the PSD values (per PSD row the product over its entries of
 *  raw control times entry factor), then per joint group row the sum of the matrix row times the inputs (raw controls
 *  and PSD values in one vector), the blend shape weights (the input of each entry), and the animated map weights
 *  (the conditional table over the inputs, limited to [ 0, 1 ]). Rows, entries and table entries beyond the
 *  count of the LOD give 0.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicInstance
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    static const UInt32 InvalidIndex = 0xFFFFFFFFu;

    CRigLogicInstance( void );

    /** Sizes the buffers for the definition, which must outlive the instance and stay unchanged; false for a definition that is not valid */
    bool Bind( const CRigLogicDefinition& definition );

    /** All controls and outputs to 0 */
    void Reset( void );

    UInt32 FindGuiControl( const CORE::CString& name ) const;

    UInt32 FindRawControl( const CORE::CString& name ) const;

    /** False for an index beyond the controls; the value is kept as given */
    bool SetGuiControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool SetRawControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool SetGuiControl( const CORE::CString& name, Float32 value );

    bool SetRawControl( const CORE::CString& name, Float32 value );

    /** The raw controls from the GUI controls: the sum of the table rows whose input is in range, limited when the definition says so */
    void MapGuiToRaw( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The outputs for the controls as they are; a LOD beyond the last uses the last */
    void Evaluate( UInt32 lod ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetGuiControlCount( void ) const;
    UInt32 GetRawControlCount( void ) const;
    UInt32 GetPsdCount( void ) const;
    UInt32 GetJointCount( void ) const;
    UInt32 GetBlendShapeCount( void ) const;
    UInt32 GetAnimatedMapCount( void ) const;

    /** The raw controls then the PSD values, as the last Evaluate() left them */
    const Float32* GetInputs( void ) const;

    /** OutputsPerJoint per joint: translation xyz, rotation xyz in degrees, scale xyz */
    const Float32* GetJointDeltas( void ) const;

    const Float32* GetBlendShapeWeights( void ) const;

    const Float32* GetAnimatedMapWeights( void ) const;

    const CRigLogicDefinition* GetDefinition( void ) const;

    private:

    CRigLogicInstance( const CRigLogicInstance& src );                /**< not implemented */
    CRigLogicInstance& operator=( const CRigLogicInstance& src );     /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TNameMap;

    const CRigLogicDefinition* m_definition;
    TNameMap m_guiNames;
    TNameMap m_rawNames;
    TFloat32Vector m_guiValues;
    TFloat32Vector m_inputs;            /**< raw controls, then PSD values */
    TFloat32Vector m_psdSeed;           /**< per PSD value 1 when it has entries, else 0 */
    TFloat32Vector m_jointDeltas;
    TFloat32Vector m_blendShapeWeights;
    TFloat32Vector m_animatedMapWeights;
    bool m_rawFromGui;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICINSTANCE_H ? */
