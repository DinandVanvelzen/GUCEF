/*
 *  pluginglueOGRE: The task consumer that runs grass cell jobs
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


#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/** Runs the CGrassCellJob of the CGrassCellTaskData of its task. The factory is registered with the task manager by COgreGlobal. */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGrassCellTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CGrassCellTaskConsumer( void );
    virtual ~CGrassCellTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGrassCellTaskConsumer( const CGrassCellTaskConsumer& src );               /**< not implemented */
    CGrassCellTaskConsumer& operator=( const CGrassCellTaskConsumer& src );    /**< not implemented */
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CGrassCellTaskConsumer, MT::CMutex >    TGrassCellTaskConsumerFactory;

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H ? */
