//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "moose_th_introTestApp.h"
#include "moose_th_introApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
moose_th_introTestApp::validParams()
{
  InputParameters params = moose_th_introApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

moose_th_introTestApp::moose_th_introTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  moose_th_introTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

moose_th_introTestApp::~moose_th_introTestApp() {}

void
moose_th_introTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  moose_th_introApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"moose_th_introTestApp"});
    Registry::registerActionsTo(af, {"moose_th_introTestApp"});
  }
}

void
moose_th_introTestApp::registerApps()
{
  registerApp(moose_th_introApp);
  registerApp(moose_th_introTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
moose_th_introTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  moose_th_introTestApp::registerAll(f, af, s);
}
extern "C" void
moose_th_introTestApp__registerApps()
{
  moose_th_introTestApp::registerApps();
}
