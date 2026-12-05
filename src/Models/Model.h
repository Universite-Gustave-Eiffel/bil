/*
** File:
** $Id: Model.h$
**
**
** Purpose:
** Unit specification for model.
**
*/
#ifndef MODEL_H
#define MODEL_H


/* Forward declarations */
struct Model_t;
struct Models_t;
struct Element_t;
struct IntFcts_t;
struct ShapeFcts_t;
struct Load_t;
struct Result_t;
struct Results_t;
struct Material_t;
struct DataFile_t;
struct ObVal_t;
struct Views_t;

/*  Typedef names of Methods */
#include <stdio.h>

using Model_SetModelProperties_t = int (Model_t*);
using Model_ComputePropertyIndex_t = int (const char*);
using Model_PrintModelProperties_t = int (Model_t*,FILE*);
using Model_ComputeInitialState_t = int (Element_t*,double);
using Model_ComputeExplicitTerms_t = int (Element_t*,double);
using Model_ComputeImplicitTerms_t = int (Element_t*,double,double);
using Model_ComputeMatrix_t = int (Element_t*,double,double,double*);
using Model_ComputeResidu_t = int (Element_t*,double,double,double*);
using Model_DefineElementProperties_t = int (Element_t*,IntFcts_t*,ShapeFcts_t*);
using Model_ComputeLoads_t = int (Element_t*,double,double,Load_t*,double*);
using Model_ReadMaterialProperties_t = int (Material_t*,DataFile_t*);
using Model_ComputeMaterialProperties_t = void (Element_t*,double);
using Model_ComputeOutputs_t = int (Element_t*,double,double*,Result_t*);


#if 0
using Model_ComputeOutputs_t1 = int (Element_t*,double,double*,Result_t*);
using Model_ComputeOutputs_t2 = int (Element_t*,double,double*,Results_t*);
#include <variant>
using Model_ComputeOutputs_t = std::variant<Model_ComputeOutputs_t1,Model_ComputeOutputs_t2>;
#define Model_GetComputeOutputs(MOD) \
        std::get_if<((MOD)->computeoutputs)->index()>((MOD)->computeoutputs)
#endif



#define Model_MaxLengthOfKeyWord        (30)
#define Model_MaxNbOfEquations          (10)
#define Model_MaxLengthOfShortTitle     (80)
#define Model_MaxLengthOfAuthorNames    (80)
#define Model_MaxNbOfViews              (Views_MaxNbOfViews)

#define Model_MaxNbOfVariables          (100)
#define Model_MaxNbOfVariableFluxes     (Model_MaxNbOfVariables)

#include "ListOfModels.h"

#define Model_NbOfListedModels          (ListOfModels_Nb)
#define Model_ListOfNames               ListOfModels_Names
#define Model_ListOfSetModelProp        ListOfModels_Methods(_SetModelProp)


extern Model_t*  (Model_New)       (Models_t*) ;
extern void      (Model_Delete)    (void*) ;
extern void      (Model_Scan)(Model_t*,DataFile_t*) ;
extern  Model_SetModelProperties_t  Model_ListOfSetModelProp ;


/* The getters */
#define Model_GetCodeNameOfModel(MOD)      ((MOD)->GetCodeNameOfModel())
#define Model_GetNbOfEquations(MOD)        ((MOD)->GetNbOfEquations())
#define Model_GetNameOfEquation(MOD)       ((MOD)->GetNameOfEquation())
#define Model_GetNameOfUnknown(MOD)        ((MOD)->GetNameOfUnknown())
#define Model_GetSequentialIndexOfUnknown(MOD) ((MOD)->GetSequentialIndexOfUnknown())
#define Model_GetParentModels(MOD)         ((MOD)->GetParentModels())
#define Model_GetShortTitle(MOD)           ((MOD)->GetShortTitle())
#define Model_GetNameOfAuthors(MOD)        ((MOD)->GetNameOfAuthors())
#define Model_GetNumericalMethod(MOD)      ((MOD)->GetNumericalMethod())
#define Model_GetObjectiveValue(MOD)       ((MOD)->GetObjectiveValue())
#define Model_GetViews(MOD)                ((MOD)->GetViews())

#define Model_GetSetModelProperties(MOD)      ((MOD)->GetSetModelProperties())
#define Model_GetReadMaterialProperties(MOD)  ((MOD)->GetReadMaterialProperties())
#define Model_GetPrintModelProperties(MOD)    ((MOD)->GetPrintModelProperties())
#define Model_GetDefineElementProperties(MOD) ((MOD)->GetDefineElementProperties())
#define Model_GetComputeInitialState(MOD)     ((MOD)->GetComputeInitialState())
#define Model_GetComputeExplicitTerms(MOD)    ((MOD)->GetComputeExplicitTerms())
#define Model_GetComputeImplicitTerms(MOD)    ((MOD)->GetComputeImplicitTerms())
#define Model_GetComputeMatrix(MOD)           ((MOD)->GetComputeMatrix())
#define Model_GetComputeResidu(MOD)           ((MOD)->GetComputeResidu())
#define Model_GetComputeLoads(MOD)            ((MOD)->GetComputeLoads())
#define Model_GetComputeOutputs(MOD)          ((MOD)->GetComputeOutputs())
#define Model_GetComputePropertyIndex(MOD)    ((MOD)->GetComputePropertyIndex())
#define Model_GetComputeMaterialProperties(MOD) ((MOD)->GetComputeMaterialProperties())


/* The setters */
#define Model_SetCodeNameOfModel(MOD,A)      ((MOD)->SetCodeNameOfModel(A))
#define Model_SetNbOfEquations(MOD,A)        ((MOD)->SetNbOfEquations(A))
#define Model_SetNameOfEquation(MOD,A)       ((MOD)->SetNameOfEquation(A))
#define Model_SetNameOfUnknown(MOD,A)        ((MOD)->SetNameOfUnknown(A))
#define Model_SetSequentialIndexOfUnknown(MOD,A) ((MOD)->SetSequentialIndexOfUnknown(A))
#define Model_SetParentModels(MOD,A)         ((MOD)->SetParentModels(A))
#define Model_SetShortTitle(MOD,A)           ((MOD)->SetShortTitle(A))
#define Model_SetNameOfAuthors(MOD,A)        ((MOD)->SetNameOfAuthors(A))
#define Model_SetNumericalMethod(MOD,A)      ((MOD)->SetNumericalMethod(A))
#define Model_SetObjectiveValue(MOD,A)       ((MOD)->SetObjectiveValue(A))
#define Model_SetViews(MOD,A)                ((MOD)->SetViews(A))

#define Model_SetSetModelProperties(MOD,A)      ((MOD)->SetSetModelProperties(A))
#define Model_SetReadMaterialProperties(MOD,A)  ((MOD)->SetReadMaterialProperties(A))
#define Model_SetPrintModelProperties(MOD,A)    ((MOD)->SetPrintModelProperties(A))
#define Model_SetDefineElementProperties(MOD,A) ((MOD)->SetDefineElementProperties(A))
#define Model_SetComputeInitialState(MOD,A)     ((MOD)->SetComputeInitialState(A))
#define Model_SetComputeExplicitTerms(MOD,A)    ((MOD)->SetComputeExplicitTerms(A))
#define Model_SetComputeImplicitTerms(MOD,A)    ((MOD)->SetComputeImplicitTerms(A))
#define Model_SetComputeMatrix(MOD,A)           ((MOD)->SetComputeMatrix(A))
#define Model_SetComputeResidu(MOD,A)           ((MOD)->SetComputeResidu(A))
#define Model_SetComputeLoads(MOD,A)            ((MOD)->SetComputeLoads(A))
#define Model_SetComputeOutputs(MOD,A)          ((MOD)->SetComputeOutputs(A))
#define Model_SetComputePropertyIndex(MOD,A)    ((MOD)->SetComputePropertyIndex(A))
#define Model_SetComputeMaterialProperties(MOD,A) ((MOD)->SetComputeMaterialProperties(A))


/* Other member functions */
#define Model_Set(MOD,...)                      ((MOD)->Set(__VA_ARGS__))
#define Model_Initialize(MOD,...)               ((MOD)->Initialize(__VA_ARGS__))
#define Model_Print(MOD)                        ((MOD)->Print())


/* Other getters */
#define Model_GetGeometry(MOD) \
        Models_GetGeometry(Model_GetParentModels(MOD))

#define Model_GetDataFile(MOD) \
        Models_GetDataFile(Model_GetParentModels(MOD))


/* Copy operations */
#define Model_CopyNameOfEquation(MOD,...)  (MOD)->CopyNameOfEquation(__VA_ARGS__)
#define Model_CopyNameOfUnknown(MOD,...)   (MOD)->CopyNameOfUnknown(__VA_ARGS__)
#define Model_CopyCodeNameOfModel(MOD,...) (MOD)->CopyCodeNameOfModel(__VA_ARGS__)
#define Model_CopyShortTitle(MOD,...)      (MOD)->CopyShortTitle(__VA_ARGS__)
#define Model_CopyNameOfAuthors(MOD,...)   (MOD)->CopyNameOfAuthors(__VA_ARGS__)

#define Model_SetDefaultNameOfUnknown(MOD,...) (MOD)->SetDefaultNameOfUnknown(__VA_ARGS__)


/* Index of equation*/
#define Model_IndexOfEquation(MOD,name) (MOD)->IndexOfEquation(name)


/* Dimension */
#define Model_GetDimension(MOD) \
        Geometry_GetDimension(Model_GetGeometry(MOD))


/* Short hands */
#define Model_SetModelProperties(MOD)  (MOD)->SetModelProperties()
#define Model_PrintModelProperties(MOD,...)  (MOD)->PrintModelProperties(__VA_ARGS__)
#define Model_ComputeMaterialProperties(MOD,...)  (MOD)->ComputeMaterialProperties(__VA_ARGS__)
#define Model_ReadMaterialProperties(MOD,...)  (MOD)->ReadMaterialProperties(__VA_ARGS__)
#define Model_DefineElementProperties(MOD,...) (MOD)->DefineElementProperties(__VA_ARGS__)
#define Model_ComputeInitialState(MOD,...)     (MOD)->ComputeInitialState(__VA_ARGS__)
#define Model_ComputeExplicitTerms(MOD,...)    (MOD)->ComputeExplicitTerms(__VA_ARGS__)
#define Model_ComputeImplicitTerms(MOD,...)    (MOD)->ComputeImplicitTerms(__VA_ARGS__)
#define Model_ComputeMatrix(MOD,...)           (MOD)->ComputeMatrix(__VA_ARGS__)
#define Model_ComputeResidu(MOD,...)           (MOD)->ComputeResidu(__VA_ARGS__)
#define Model_ComputeLoads(MOD,...)            (MOD)->ComputeLoads(__VA_ARGS__)
#define Model_ComputeOutputs(MOD,...)          (MOD)->ComputeOutputs(__VA_ARGS__)
#define Model_ComputePropertyIndex(MOD,...)    (MOD)->ComputePropertyIndex(__VA_ARGS__)


#include <string.h>
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>

struct Model_t {
  private:
  Model_SetModelProperties_t*       _setmodelprop ;
  Model_ReadMaterialProperties_t*   _readmatprop ;
  Model_PrintModelProperties_t*     _printmodelprop ;
  Model_DefineElementProperties_t*  _defineelementprop ;
  Model_ComputeInitialState_t*      _computeinitialstate ;
  Model_ComputeExplicitTerms_t*     _computeexplicitterms ;
  Model_ComputeImplicitTerms_t*     _computeimplicitterms ;
  Model_ComputeMatrix_t*            _computematrix ;
  Model_ComputeResidu_t*            _computeresidu ;
  Model_ComputeLoads_t*             _computeloads ;
  Model_ComputeOutputs_t*           _computeoutputs ;
  Model_ComputePropertyIndex_t*     _computepropertyindex ;
  Model_ComputeMaterialProperties_t* _ComputeMaterialProperties ;
    
  char*   _codename ;          /* code name of the model */
  char*   _shorttitle ;        /* Short title of the model */
  char*   _authors ;           /* Authors of the model */
  size_t _nbofequations ;    /* Number of equations */
  char**   _nameofequations ;  /* Names of equations */
  char**   _nameofunknowns ;   /* Names of unknowns */
  int*     _sequentialindex ;  /* Sequential indexes of unknowns/equations */
  Models_t*  _parentmodels ;   /* Models which this model belongs to */
  void*    _numericalmethod ;  /* Numerical method */
  ObVal_t* _obval ;            /* Objective values of unknowns */
  Views_t* _views ;            /* Views */

  public:
  Model_t(Models_t* = nullptr);
  virtual ~Model_t();
  /* The getters */
  Model_SetModelProperties_t*       GetSetModelProperties(){return _setmodelprop ;}
  Model_ReadMaterialProperties_t*   GetReadMaterialProperties(){return _readmatprop ;}
  Model_PrintModelProperties_t*     GetPrintModelProperties(){return _printmodelprop ;}
  Model_DefineElementProperties_t*  GetDefineElementProperties(){return _defineelementprop ;}
  Model_ComputeInitialState_t*      GetComputeInitialState(){return _computeinitialstate ;}
  Model_ComputeExplicitTerms_t*     GetComputeExplicitTerms(){return _computeexplicitterms ;}
  Model_ComputeImplicitTerms_t*     GetComputeImplicitTerms(){return _computeimplicitterms ;}
  Model_ComputeMatrix_t*            GetComputeMatrix(){return _computematrix ;}
  Model_ComputeResidu_t*            GetComputeResidu(){return _computeresidu ;}
  Model_ComputeLoads_t*             GetComputeLoads(){return _computeloads ;}
  Model_ComputeOutputs_t*           GetComputeOutputs(){return _computeoutputs ;}
  Model_ComputePropertyIndex_t*     GetComputePropertyIndex(){return _computepropertyindex ;}
  Model_ComputeMaterialProperties_t* GetComputeMaterialProperties(){return _ComputeMaterialProperties ;}
  char*   GetCodeNameOfModel(){return _codename ;}
  char*   GetShortTitle(){return _shorttitle ;}
  char*   GetNameOfAuthors(){return _authors ;}
  size_t  GetNbOfEquations(){return _nbofequations ;}
  char**  GetNameOfEquation(){return _nameofequations ;}
  char**  GetNameOfUnknown(){return _nameofunknowns ;}
  int*    GetSequentialIndexOfUnknown(){return _sequentialindex ;}
  Models_t*  GetParentModels(){return _parentmodels ;}
  void*    GetNumericalMethod(){return _numericalmethod ;}
  ObVal_t* GetObjectiveValue(){return _obval ;}
  Views_t* GetViews(){return _views ;}


  /* The setters */
  void SetSetModelProperties(Model_SetModelProperties_t* a){_setmodelprop = a;}
  void SetReadMaterialProperties(Model_ReadMaterialProperties_t* a){_readmatprop = a;}
  void SetPrintModelProperties(Model_PrintModelProperties_t* a){_printmodelprop = a;}
  void SetDefineElementProperties(Model_DefineElementProperties_t* a){_defineelementprop = a;}
  void SetComputeInitialState(Model_ComputeInitialState_t* a){_computeinitialstate = a;}
  void SetComputeExplicitTerms(Model_ComputeExplicitTerms_t* a){_computeexplicitterms = a;}
  void SetComputeImplicitTerms(Model_ComputeImplicitTerms_t* a){_computeimplicitterms = a;}
  void SetComputeMatrix(Model_ComputeMatrix_t* a){_computematrix = a;}
  void SetComputeResidu(Model_ComputeResidu_t* a){_computeresidu = a;}
  void SetComputeLoads(Model_ComputeLoads_t* a){_computeloads = a;}
  void SetComputeOutputs(Model_ComputeOutputs_t* a){_computeoutputs = a;}
  void SetComputePropertyIndex(Model_ComputePropertyIndex_t* a){_computepropertyindex = a;}
  void SetComputeMaterialProperties(Model_ComputeMaterialProperties_t* a){_ComputeMaterialProperties = a;}
  void SetCodeNameOfModel(char* a){_codename = a;}
  void SetShortTitle(char* a){_shorttitle = a;}
  void SetNameOfAuthors(char* a){_authors = a;}
  void SetNbOfEquations(size_t a){_nbofequations = a;}
  void SetNameOfEquation(char** a){_nameofequations = a;}
  void SetNameOfUnknown(char** a){_nameofunknowns = a;}
  void SetSequentialIndexOfUnknown(int* a){_sequentialindex = a;}
  void SetParentModels(Models_t* a){_parentmodels = a;}
  void SetNumericalMethod(void* a){_numericalmethod = a;}
  void SetObjectiveValue(ObVal_t* a){_obval = a;}
  void SetViews(Views_t* a){_views = a;}

  /* Copy operations */
  void CopyNameOfEquation(int const& index,char const* name) {
    strcpy(GetNameOfEquation()[index],name);
  }

  void CopyNameOfUnknown(int const& index,char const* name) {
    strcpy(GetNameOfUnknown()[index],name);
  }

  void CopyCodeNameOfModel(char const* codename) {
    strcpy(GetCodeNameOfModel(),codename);
  }

  void CopyShortTitle(char const* title) {
    strcpy(GetShortTitle(),title);
  }

  void CopyNameOfAuthors(char const* authors) {
    strcpy(GetNameOfAuthors(),authors);
  }

  void SetDefaultNameOfUnknown(int index, char const* name) {
    if(GetNameOfUnknown()[index][0] == '\0') {
      CopyNameOfUnknown(index, name);
    }
  }

  /* The callers */
  virtual int SetModelProperties(){
    if(_setmodelprop) {
      return _setmodelprop(this);
    }
    return(-1);
  }
  virtual int PrintModelProperties(FILE* file){
    if(_printmodelprop) {
      return _printmodelprop(this,file);
    }
    return(-1);
  }
  virtual void ComputeMaterialProperties(Element_t* elem,double t){
    if(_ComputeMaterialProperties) {
      return _ComputeMaterialProperties(elem,t);
    }
  }
  virtual int ReadMaterialProperties(Material_t* mat,DataFile_t* datafile){
    if(_readmatprop) {
      return _readmatprop(mat,datafile);
    }
    return(0);
  }
  virtual int DefineElementProperties(Element_t* elem,IntFcts_t* intfcts,ShapeFcts_t* shapefcts){
    if(_defineelementprop) {
      return _defineelementprop(elem,intfcts,shapefcts);
    }
    return(-1);
  }
  virtual int ComputeInitialState(Element_t* elem,double time){
    if(_computeinitialstate) {
      return _computeinitialstate(elem,time);
    }
    return(-1);
  }
  virtual int ComputeExplicitTerms(Element_t* elem,double time){
    if(_computeexplicitterms) {
      return _computeexplicitterms(elem,time);
    }
    return(-1);
  }
  virtual int ComputeImplicitTerms(Element_t* elem,double time,double dt){
    if(_computeimplicitterms) {
      return _computeimplicitterms(elem,time,dt);
    }
    return(-1);
  }
  virtual int ComputeMatrix(Element_t* elem,double time,double dt,double* matrix){
    if(_computematrix) {
      return _computematrix(elem,time,dt,matrix);
    }
    return(-1);
  }
  virtual int ComputeResidu(Element_t* elem,double time,double dt,double* residu){
    if(_computeresidu) {
      return _computeresidu(elem,time,dt,residu);
    }
    return(-1);
  }
  virtual int ComputeLoads(Element_t* elem,double time,double dt,Load_t* load,double* loadvec){
    if(_computeloads) {
      return _computeloads(elem,time,dt,load,loadvec);
    }
    return(-1);
  }
  virtual int ComputeOutputs(Element_t* elem,double time,double* outputs,Result_t* result){
    if(_computeoutputs) {
      return _computeoutputs(elem,time,outputs,result);
    }
    return(0);
  }
  virtual int ComputePropertyIndex(const char* name){
    if(_computepropertyindex) {
      return _computepropertyindex(name);
    }
    return(-1);
  }

  void Set(...) = delete;
  void Set(char const* codename){
    CopyCodeNameOfModel(codename);
    if(SetModelProperties() < 0) {
      Initialize(codename) ;
      SetModelProperties();
    }
  }
  void Set(char const* codename,char const* name_equ,char const* name_unk){
    std::string name_equ_str(name_equ);
    std::string name_unk_str(name_unk);
    auto split = [](const std::string& s) {
      std::vector<std::string> v;
      std::stringstream ss(s);
      std::string token;
      while(std::getline(ss,token,',')) v.push_back(token);
      return v;
    };

    Set(codename,split(name_equ_str),split(name_unk_str)) ;
  }
  void Set(char const* codename,std::vector<std::string> const& name_equ,std::vector<std::string> const& name_unk){
    /* Code name of the model */
    Set(codename) ;
      
    {
      size_t neq = GetNbOfEquations() ;
      size_t n = std::min(name_equ.size(),name_unk.size()) ;
      
      for(size_t i = 0 ; i < n ; i++) {
        size_t j = IndexOfEquation(name_equ[i].c_str()) ;

        if(j < neq) {
          CopyNameOfUnknown(j,name_unk[i].c_str());
        } else {
          break;
        }
      }
    }

    /* To account for the new unknown and equation names */ 
    SetModelProperties();
  }

  void Initialize(char const* codename){
    size_t n_models = Model_NbOfListedModels ;
    const char* modelnames[] = {Model_ListOfNames} ;
    Model_SetModelProperties_t* xModel_SetModelProperties[] = {Model_ListOfSetModelProp} ;
    size_t i = 0 ;
  
    while(i < n_models && strcmp(modelnames[i],codename)) i++ ;
    
    if(i < n_models) {
      CopyCodeNameOfModel(codename);
      SetSetModelProperties(xModel_SetModelProperties[i]) ;
    } else {
      CopyCodeNameOfModel("\0");
      printf("No model named %s",codename) ;
    }
  }

  /* Methods */
  size_t IndexOfEquation(char const* name) {
    for(size_t i = 0 ; i < _nbofequations ; i++) {
      if(strcmp(_nameofequations[i],name) == 0) return(i);
    }
    return(Model_MaxNbOfEquations+1);
  }

  void Print(void) {
    #define PRINT(...) fprintf(stdout,__VA_ARGS__)
    int c2 = 40 ;
    size_t nb_eqn = GetNbOfEquations() ;
    char* codename = GetCodeNameOfModel() ;
    char** name_eqn = GetNameOfEquation() ;
    char** name_unk = GetNameOfUnknown() ;

    PRINT("\t Model = %s\n",codename) ;
    PRINT("\t Equations:\n") ;
    PRINT("\t Nb of equations = %zu\n",nb_eqn) ;
      
    for(size_t j = 0 ; j < nb_eqn ; j++) {
      int n = PRINT("\t equation(%zu): (%s)",j + 1,name_eqn[j]) ;
      
      while(n < c2) n += PRINT(" ") ;
        
      n += PRINT("unknown(%zu): (%s)",j + 1,name_unk[j]) ;
        
      PRINT("\n") ;
    }
    #undef PRINT
  }
} ;


#include <cstring>
#include "Mry.h"
#include "Views.h"
#include "Models.h"
#include "ObVal.h"

inline Model_t::Model_t(Models_t* models)
{
  SetParentModels(models);
  
  {
    /* Allocation of space for name of equations */
    {
      char** names = (char**) Mry_New(char*,Model_MaxNbOfEquations) ;
      
      SetNameOfEquation(names) ;
    }
      
    {
      char* name = (char*) Mry_New(char,Model_MaxLengthOfKeyWord*Model_MaxNbOfEquations) ;
    
      {
        for(int j = 0 ; j < Model_MaxNbOfEquations ; j++) {
          char* name_j = name + j*Model_MaxLengthOfKeyWord;

          GetNameOfEquation()[j] = name_j;
          strcpy(name_j,"\0");
        }
      }
    }
    
    
    /* Allocation of space for name of unknowns */
    {
      char** names = (char**) Mry_New(char*,Model_MaxNbOfEquations) ;
    
      SetNameOfUnknown(names) ;
    }
      
    {
      char* name = (char*) Mry_New(char,Model_MaxLengthOfKeyWord*Model_MaxNbOfEquations) ;
    
      {
        for(int j = 0 ; j < Model_MaxNbOfEquations ; j++) {
          char* name_j = name + j*Model_MaxLengthOfKeyWord;
          
          GetNameOfUnknown()[j]  = name_j;
          strcpy(name_j,"\0");
        }
      }
    }
    
    
    /* Allocation of space for the sequential indexes of unknowns/equations */
    {
      int* ind = (int*) Mry_New(int,Model_MaxNbOfEquations) ;
    
      SetSequentialIndexOfUnknown(ind) ;
    }
    
    
    /* Allocation of space for code name of the model */
    {
      char* name = (char*) Mry_New(char,Model_MaxLengthOfKeyWord) ;
      
      SetCodeNameOfModel(name) ;
    }
  
    
    /* Allocation of space for short title of the model */
    {
      char* name = (char*) Mry_New(char,Model_MaxLengthOfShortTitle) ;
      
      SetShortTitle(name);
      strcpy(name,"\0");
    }
  
    
    /* Allocation of space for name of authors */
    {
      char* name = (char*) Mry_New(char,Model_MaxLengthOfAuthorNames) ;
    
      SetNameOfAuthors(name) ;
      strcpy(name,"\0") ;
    }
    
    
    /* Allocation of space for objective values */
    {
      ObVal_t* obval = (ObVal_t*) Mry_New(ObVal_t,Model_MaxNbOfEquations) ;
    
      SetObjectiveValue(obval) ;
    }
    
    
    /* Allocation of space for views */
    {
      Views_t* views = Views_Create(Model_MaxNbOfViews) ;
      
      SetViews(views) ;
    }
  }
}

inline  Model_t::~Model_t()
{ 
  {
    {
      char** names = GetNameOfEquation() ;
      
      if(names) {
        char* name = GetNameOfEquation()[0] ;
    
        if(name) {
          Mry_Free(name) ;
        }

        Mry_Free(names) ;
        SetNameOfEquation(nullptr) ;
      }
    }
    
    {
      char** names = GetNameOfUnknown() ;
      
      if(names) {
        char* name = GetNameOfUnknown()[0] ;
    
        if(name) {
          Mry_Free(name) ;
        }

        Mry_Free(names) ;
        SetNameOfUnknown(nullptr) ;
      }
    }
    
    {
      int* ind = GetSequentialIndexOfUnknown() ;
    
      if(ind) {
        Mry_Free(ind) ;
        SetSequentialIndexOfUnknown(nullptr) ;
      }
    }
    
    {
      char* name = GetCodeNameOfModel() ;
      
      if(name) {
        Mry_Free(name) ;
        SetCodeNameOfModel(nullptr) ;
      }
    }
    
    {
      char* name = GetShortTitle() ;
      
      if(name) {
        Mry_Free(name) ;
        SetShortTitle(nullptr) ;
      }
    }
    
    {
      char* name = GetNameOfAuthors() ;
      
      if(name) {
        Mry_Free(name) ;
        SetNameOfAuthors(nullptr) ;
      }
    }
    
    {
      ObVal_t* obval = GetObjectiveValue() ;
      
      if(obval) {
        Mry_Free(obval) ;
        SetObjectiveValue(nullptr) ;
      }
    }
    
    {
      Views_t* views = GetViews() ;
      
      if(views) {
        Views_Delete(views) ;
        Mry_Free(views) ;
        SetViews(nullptr) ;
      }
    }
  }
}


/* Old notations which should be eliminated */
#define MAX_EQUATIONS     Model_MaxNbOfEquations


/* Need for the macros */
#include "Geometry.h"
#endif
