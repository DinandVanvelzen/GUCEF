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

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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

class CModule;
class CAnimationNameTable;
class CAnimationSerialExecutor;
class CAnimationTaskPoolExecutor;
class CAnimationCodecRegistry;
class CAnimationGraphNodeRegistry;
class CPoseModifierRegistry;
class CProceduralClipGeneratorRegistry;
class CRigProfileRegistry;
class CRigUnitRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Singular singleton providing access to all global animation systems.
 *  Every module-wide object of this module is owned here, so creation and initialisation order is explicit.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationGlobal
{
    public:

    /**
     *  The instance, created on first use after the global classes of the modules this module depends on. Thread-safe:
     *  when several threads make the first call together, one creates and initialises the instance and the others wait
     *  until it is complete. After that a call is one acquire load (lock-free, realtime-safe).
     */
    static CAnimationGlobal* Instance( void );

    /** The table of the names of events, markers and track targets */
    CAnimationNameTable& GetNameTable( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The codecs of the animation file forms, with the built-in ones registered */
    CAnimationCodecRegistry& GetCodecRegistry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The rig profiles, alias tables and synonyms, with the built-in ones registered */
    CRigProfileRegistry& GetRigProfileRegistry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The units of rig programs, with the built-in ones registered; plugins add theirs */
    CRigUnitRegistry& GetRigUnitRegistry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The pose modifier types, with the built-in ones registered; plugins add theirs */
    CPoseModifierRegistry& GetPoseModifierRegistry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The procedural clip generator types, with the built-in ones registered; plugins add theirs */
    CProceduralClipGeneratorRegistry& GetProceduralClipGeneratorRegistry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The node kinds of animation graphs, with the built-in ones registered; plugins add theirs */
    CAnimationGraphNodeRegistry& GetGraphNodeRegistry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The calling-thread executor: the default of CAnimationUpdateBatch */
    CAnimationSerialExecutor& GetSerialExecutor( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The shared multi-core executor: worker tasks on the pool "AnimationWorkers", the logical CPUs minus one by
     *  default, started on its first run and stopped when the module unloads
     */
    CAnimationTaskPoolExecutor& GetTaskPoolExecutor( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:
    friend class CModule;

    static void Deinstance( void );

    /** The slow path of Instance(): one thread creates, the others wait for the publication */
    static CAnimationGlobal* CreateInstance( void );

    private:

    CAnimationGlobal( void );

    ~CAnimationGlobal();

    /** Creates the owned global systems in their dependency order, after the instance exists */
    void Initialize( void );

    CAnimationGlobal( const CAnimationGlobal& src );            /**< not implemented */
    CAnimationGlobal& operator=( const CAnimationGlobal& src ); /**< not implemented */

    private:

    CAnimationNameTable* m_nameTable;
    CAnimationCodecRegistry* m_codecRegistry;
    CRigProfileRegistry* m_rigProfileRegistry;
    CRigUnitRegistry* m_rigUnitRegistry;
    CPoseModifierRegistry* m_poseModifierRegistry;
    CProceduralClipGeneratorRegistry* m_generatorRegistry;
    CAnimationGraphNodeRegistry* m_graphNodeRegistry;
    CAnimationSerialExecutor* m_serialExecutor;
    CAnimationTaskPoolExecutor* m_taskPoolExecutor;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */
