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

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPECOOKTASKCONSUMER_H
#define GUCEF_PHYSICS_CTPHYSICSSHAPECOOKTASKCONSUMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#include "gucefPHYSICS_CTPhysicsShapeDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H ? */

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
 *  CORE::CTaskConsumer executing asynchronous shape cooking on a thread pool
 *  and completing a CORE::CFutureResultSource with the resulting TPhysicsShapePtr
 *  as CICloneable task result data.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsShapeCookTaskConsumer : public CORE::CTaskConsumer
{
    public:

    typedef CTPhysicsShapeDesc< T > TShapeDesc;
    typedef typename CTPhysicsShape< T >::TPhysicsShapePtr TPhysicsShapePtr;

    static const CORE::CString TaskType;

    CTPhysicsShapeCookTaskConsumer( const TShapeDesc& desc, const CORE::CFutureResultSource& futureSource );
    virtual ~CTPhysicsShapeCookTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTPhysicsShapeCookTaskConsumer( const CTPhysicsShapeCookTaskConsumer& src );
    CTPhysicsShapeCookTaskConsumer& operator=( const CTPhysicsShapeCookTaskConsumer& src );

    TShapeDesc m_desc;
    CORE::CFutureResultSource m_futureSource;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeCookTaskConsumer< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeCookTaskConsumer< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeCookTaskConsumer< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPECOOKTASKCONSUMER_H ? */
