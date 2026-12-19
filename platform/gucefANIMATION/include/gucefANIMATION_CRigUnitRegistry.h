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

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_ANIMATION_CIRIGUNIT_H
#include "gucefANIMATION_CIRigUnit.h"
#define GUCEF_ANIMATION_CIRIGUNIT_H
#endif /* GUCEF_ANIMATION_CIRIGUNIT_H ? */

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
 *  The rig units by name: an abstract factory of CIRigUnit. The units of set A (transforms, math, control flow,
 *  simulation, queries, full body IK) are registered from the start; plugins register factories of their own units
 *  (CORE::CTFactory< CIRigUnit, CMyUnit, MT::CMutex >) and unregister them before they unload, once no program instance
 *  holds a product of theirs. One factory may be registered under several names: a product learns the name of its node
 *  in Bind(). A registration replaces the unit of that name. Observers of GetAbstractFactory() learn of registrations
 *  and removals through its events. The module's registry is owned by CAnimationGlobal. Thread-safe; creating allocates.
 *
 *  The names are those of the units of the Unreal Control Rig without the type prefix and the pin signature: the
 *  function names "FRigUnit_GetTransform::Execute" and "FRigVMFunction_MathFloatAdd::Execute" and the dispatch names
 *  "DISPATCH_RigVMDispatch_If::Condition:bool,True:float" all name a unit by NormalizeName(): "GetTransform",
 *  "MathFloatAdd", "If". A few units have aliases ("SequenceExecution" is "Sequence"). The look up by name is not case
 *  sensitive.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitRegistry
{
    public:

    typedef CORE::CTAbstractFactory< CORE::CString, CIRigUnit, MT::CMutex > TAbstractFactory;
    typedef TAbstractFactory::TFactory TFactory;
    typedef TAbstractFactory::TProductPtr TProductPtr;

    CRigUnitRegistry( void );

    ~CRigUnitRegistry();

    /** Adds a unit, or replaces the one of that name. The factory stays owned by the caller and must outlive the registration */
    bool RegisterUnit( const CORE::CString& unitName, TFactory& factory );

    void UnregisterUnit( const CORE::CString& unitName );

    /** Whether a unit of the name (any form NormalizeName() accepts) is registered */
    bool IsRegistered( const CORE::CString& unitName ) const;

    /** The canonical names of the registered units */
    void ObtainUnitNames( CORE::CString::StringSet& unitNames ) const;

    /** A product of the unit, NULL for an unknown name */
    TProductPtr Create( const CORE::CString& unitName ) const;

    /** The abstract factory, for its registration events */
    TAbstractFactory& GetAbstractFactory( void );

    /**
     *  The canonical name of a unit name as the editor stores it: the text before the first "::" without the prefixes
     *  "FRigUnit_", "FRigVMFunction_", "DISPATCH_RigVMDispatch_" and their relatives, with the aliases applied.
     */
    static CORE::CString NormalizeName( const CORE::CString& unitName );

    private:

    CRigUnitRegistry( const CRigUnitRegistry& src );              /**< not implemented */
    CRigUnitRegistry& operator=( const CRigUnitRegistry& src );   /**< not implemented */

    private:

    class CBuiltInFactories;

    CBuiltInFactories* m_builtIn;
    mutable TAbstractFactory m_factory;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */
