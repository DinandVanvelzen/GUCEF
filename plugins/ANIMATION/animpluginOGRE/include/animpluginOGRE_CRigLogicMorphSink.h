/*
 *  animpluginOGRE: applies the blend shape weights of a rig logic to the morph poses of an entity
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H
#define GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H

#ifndef GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H
#include "gucefANIMATION_CIRigLogicWeightSink.h"
#define GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H
#endif /* GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#include "animpluginOGRE_COgreMorphWeightApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H ? */

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/**
 *  Gives the blend shape weights of a rig logic evaluation to the morph weights of an entity (COgreMorphWeightApplier): blend shape i of
 *  the definition drives the pose named like it (COgreMorphWeightApplier::FindWeight()). Bind() finds the poses, Allocates; the callback
 *  allocates nothing. The applier is not owned and must be attached; Apply() of the applier is called by the owner after the update.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP CRigLogicMorphSink : public ANIMATION::CIRigLogicWeightSink
{
    public:

    CRigLogicMorphSink( void );

    virtual ~CRigLogicMorphSink() GUCEF_VIRTUAL_OVERRIDE;

    /** Finds the pose of every blend shape of 'definition'; returns the number of blend shapes that have one */
    UInt32 Bind( const ANIMATION::CRigLogicDefinition& definition, COgreMorphWeightApplier& applier );

    void Unbind( void );

    virtual void OnRigLogicWeights( const ANIMATION::CRigLogicDefinition& definition   ,
                                    const Float32* blendShapeWeights                   ,
                                    UInt32 blendShapeCount                             ,
                                    const Float32* animatedMapWeights                  ,
                                    UInt32 animatedMapCount                            ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    private:

    CRigLogicMorphSink( const CRigLogicMorphSink& src );              /**< not implemented */
    CRigLogicMorphSink& operator=( const CRigLogicMorphSink& src );   /**< not implemented */

    private:

    COgreMorphWeightApplier* m_applier;
    GUCEF::vector< Int32 > m_weightOfShape;     /**< per blend shape the weight of the applier, -1 for none */
};

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

#endif /* GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H ? */
