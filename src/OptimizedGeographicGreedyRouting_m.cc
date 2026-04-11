//
// Generated file, do not edit! Created by nedtool 5.6 from OptimizedGeographicGreedyRouting.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include "OptimizedGeographicGreedyRouting_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

namespace {
template <class T> inline
typename std::enable_if<std::is_polymorphic<T>::value && std::is_base_of<omnetpp::cObject,T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)(static_cast<const omnetpp::cObject *>(t));
}

template <class T> inline
typename std::enable_if<std::is_polymorphic<T>::value && !std::is_base_of<omnetpp::cObject,T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)dynamic_cast<const void *>(t);
}

template <class T> inline
typename std::enable_if<!std::is_polymorphic<T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)static_cast<const void *>(t);
}

}

namespace inet {

// forward
template<typename T, typename A>
std::ostream& operator<<(std::ostream& out, const std::vector<T,A>& vec);

// Template rule to generate operator<< for shared_ptr<T>
template<typename T>
inline std::ostream& operator<<(std::ostream& out,const std::shared_ptr<T>& t) { return out << t.get(); }

// Template rule which fires if a struct or class doesn't have operator<<
template<typename T>
inline std::ostream& operator<<(std::ostream& out,const T&) {return out;}

// operator<< for std::vector<T>
template<typename T, typename A>
inline std::ostream& operator<<(std::ostream& out, const std::vector<T,A>& vec)
{
    out.put('{');
    for(typename std::vector<T,A>::const_iterator it = vec.begin(); it != vec.end(); ++it)
    {
        if (it != vec.begin()) {
            out.put(','); out.put(' ');
        }
        out << *it;
    }
    out.put('}');

    char buf[32];
    sprintf(buf, " (size=%u)", (unsigned int)vec.size());
    out.write(buf, strlen(buf));
    return out;
}

EXECUTE_ON_STARTUP(
    omnetpp::cEnum *e = omnetpp::cEnum::find("inet::GpsrForwardingMode");
    if (!e) omnetpp::enums.getInstance()->add(e = new omnetpp::cEnum("inet::GpsrForwardingMode"));
    e->insert(GREEDY_ROUTING, "GREEDY_ROUTING");
    e->insert(BACKUP_ROUTING, "BACKUP_ROUTING");
)

EXECUTE_ON_STARTUP(
    omnetpp::cEnum *e = omnetpp::cEnum::find("inet::GpsrPlanarizationMode");
    if (!e) omnetpp::enums.getInstance()->add(e = new omnetpp::cEnum("inet::GpsrPlanarizationMode"));
    e->insert(GPSR_NO_PLANARIZATION, "GPSR_NO_PLANARIZATION");
    e->insert(GPSR_GG_PLANARIZATION, "GPSR_GG_PLANARIZATION");
    e->insert(GPSR_RNG_PLANARIZATION, "GPSR_RNG_PLANARIZATION");
)

class L3AddressVectorDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
    };
  public:
    L3AddressVectorDescriptor();
    virtual ~L3AddressVectorDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(L3AddressVectorDescriptor)

L3AddressVectorDescriptor::L3AddressVectorDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::L3AddressVector)), "")
{
    propertynames = nullptr;
}

L3AddressVectorDescriptor::~L3AddressVectorDescriptor()
{
    delete[] propertynames;
}

bool L3AddressVectorDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<L3AddressVector *>(obj)!=nullptr;
}

const char **L3AddressVectorDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = { "existingClass",  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *L3AddressVectorDescriptor::getProperty(const char *propertyname) const
{
    if (!strcmp(propertyname, "existingClass")) return "";
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int L3AddressVectorDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 0+basedesc->getFieldCount() : 0;
}

unsigned int L3AddressVectorDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    return 0;
}

const char *L3AddressVectorDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

int L3AddressVectorDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *L3AddressVectorDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

const char **L3AddressVectorDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *L3AddressVectorDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int L3AddressVectorDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    L3AddressVector *pp = (L3AddressVector *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *L3AddressVectorDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    L3AddressVector *pp = (L3AddressVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string L3AddressVectorDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    L3AddressVector *pp = (L3AddressVector *)object; (void)pp;
    switch (field) {
        default: return "";
    }
}

bool L3AddressVectorDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    L3AddressVector *pp = (L3AddressVector *)object; (void)pp;
    switch (field) {
        default: return false;
    }
}

const char *L3AddressVectorDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

void *L3AddressVectorDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    L3AddressVector *pp = (L3AddressVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

class CoordVectorDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
    };
  public:
    CoordVectorDescriptor();
    virtual ~CoordVectorDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(CoordVectorDescriptor)

CoordVectorDescriptor::CoordVectorDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::CoordVector)), "")
{
    propertynames = nullptr;
}

CoordVectorDescriptor::~CoordVectorDescriptor()
{
    delete[] propertynames;
}

bool CoordVectorDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<CoordVector *>(obj)!=nullptr;
}

const char **CoordVectorDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = { "existingClass",  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *CoordVectorDescriptor::getProperty(const char *propertyname) const
{
    if (!strcmp(propertyname, "existingClass")) return "";
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int CoordVectorDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 0+basedesc->getFieldCount() : 0;
}

unsigned int CoordVectorDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    return 0;
}

const char *CoordVectorDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

int CoordVectorDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *CoordVectorDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

const char **CoordVectorDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *CoordVectorDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int CoordVectorDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    CoordVector *pp = (CoordVector *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *CoordVectorDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    CoordVector *pp = (CoordVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string CoordVectorDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    CoordVector *pp = (CoordVector *)object; (void)pp;
    switch (field) {
        default: return "";
    }
}

bool CoordVectorDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    CoordVector *pp = (CoordVector *)object; (void)pp;
    switch (field) {
        default: return false;
    }
}

const char *CoordVectorDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

void *CoordVectorDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    CoordVector *pp = (CoordVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

class DoubleVectorDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
    };
  public:
    DoubleVectorDescriptor();
    virtual ~DoubleVectorDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(DoubleVectorDescriptor)

DoubleVectorDescriptor::DoubleVectorDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::DoubleVector)), "")
{
    propertynames = nullptr;
}

DoubleVectorDescriptor::~DoubleVectorDescriptor()
{
    delete[] propertynames;
}

bool DoubleVectorDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DoubleVector *>(obj)!=nullptr;
}

const char **DoubleVectorDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = { "existingClass",  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *DoubleVectorDescriptor::getProperty(const char *propertyname) const
{
    if (!strcmp(propertyname, "existingClass")) return "";
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int DoubleVectorDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 0+basedesc->getFieldCount() : 0;
}

unsigned int DoubleVectorDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    return 0;
}

const char *DoubleVectorDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

int DoubleVectorDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *DoubleVectorDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

const char **DoubleVectorDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *DoubleVectorDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int DoubleVectorDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    DoubleVector *pp = (DoubleVector *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *DoubleVectorDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    DoubleVector *pp = (DoubleVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DoubleVectorDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    DoubleVector *pp = (DoubleVector *)object; (void)pp;
    switch (field) {
        default: return "";
    }
}

bool DoubleVectorDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    DoubleVector *pp = (DoubleVector *)object; (void)pp;
    switch (field) {
        default: return false;
    }
}

const char *DoubleVectorDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

void *DoubleVectorDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    DoubleVector *pp = (DoubleVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

class IntegerVectorDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
    };
  public:
    IntegerVectorDescriptor();
    virtual ~IntegerVectorDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(IntegerVectorDescriptor)

IntegerVectorDescriptor::IntegerVectorDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::IntegerVector)), "")
{
    propertynames = nullptr;
}

IntegerVectorDescriptor::~IntegerVectorDescriptor()
{
    delete[] propertynames;
}

bool IntegerVectorDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<IntegerVector *>(obj)!=nullptr;
}

const char **IntegerVectorDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = { "existingClass",  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *IntegerVectorDescriptor::getProperty(const char *propertyname) const
{
    if (!strcmp(propertyname, "existingClass")) return "";
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int IntegerVectorDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 0+basedesc->getFieldCount() : 0;
}

unsigned int IntegerVectorDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    return 0;
}

const char *IntegerVectorDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

int IntegerVectorDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *IntegerVectorDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

const char **IntegerVectorDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *IntegerVectorDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int IntegerVectorDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    IntegerVector *pp = (IntegerVector *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *IntegerVectorDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    IntegerVector *pp = (IntegerVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string IntegerVectorDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    IntegerVector *pp = (IntegerVector *)object; (void)pp;
    switch (field) {
        default: return "";
    }
}

bool IntegerVectorDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    IntegerVector *pp = (IntegerVector *)object; (void)pp;
    switch (field) {
        default: return false;
    }
}

const char *IntegerVectorDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    return nullptr;
}

void *IntegerVectorDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    IntegerVector *pp = (IntegerVector *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(OptimizedGeographicGreedyRoutingBeacon)

OptimizedGeographicGreedyRoutingBeacon::OptimizedGeographicGreedyRoutingBeacon() : ::inet::FieldsChunk()
{
}

OptimizedGeographicGreedyRoutingBeacon::OptimizedGeographicGreedyRoutingBeacon(const OptimizedGeographicGreedyRoutingBeacon& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

OptimizedGeographicGreedyRoutingBeacon::~OptimizedGeographicGreedyRoutingBeacon()
{
}

OptimizedGeographicGreedyRoutingBeacon& OptimizedGeographicGreedyRoutingBeacon::operator=(const OptimizedGeographicGreedyRoutingBeacon& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void OptimizedGeographicGreedyRoutingBeacon::copy(const OptimizedGeographicGreedyRoutingBeacon& other)
{
    this->address = other.address;
    this->position = other.position;
    this->betweenness = other.betweenness;
    this->queueLength = other.queueLength;
    this->oneHopNeighborAddresses = other.oneHopNeighborAddresses;
    this->oneHopNeighborPositions = other.oneHopNeighborPositions;
    this->oneHopNeighborBetweennesses = other.oneHopNeighborBetweennesses;
    this->oneHopNeighborQueueLengths = other.oneHopNeighborQueueLengths;
    this->twoHopNeighborAddresses = other.twoHopNeighborAddresses;
    this->twoHopNeighborPositions = other.twoHopNeighborPositions;
    this->twoHopNeighborBetweennesses = other.twoHopNeighborBetweennesses;
    this->twoHopNeighborQueueLengths = other.twoHopNeighborQueueLengths;
    this->threeHopNeighborAddresses = other.threeHopNeighborAddresses;
    this->threeHopNeighborPositions = other.threeHopNeighborPositions;
    this->threeHopNeighborBetweennesses = other.threeHopNeighborBetweennesses;
    this->threeHopNeighborQueueLengths = other.threeHopNeighborQueueLengths;
}

void OptimizedGeographicGreedyRoutingBeacon::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->address);
    doParsimPacking(b,this->position);
    doParsimPacking(b,this->betweenness);
    doParsimPacking(b,this->queueLength);
    doParsimPacking(b,this->oneHopNeighborAddresses);
    doParsimPacking(b,this->oneHopNeighborPositions);
    doParsimPacking(b,this->oneHopNeighborBetweennesses);
    doParsimPacking(b,this->oneHopNeighborQueueLengths);
    doParsimPacking(b,this->twoHopNeighborAddresses);
    doParsimPacking(b,this->twoHopNeighborPositions);
    doParsimPacking(b,this->twoHopNeighborBetweennesses);
    doParsimPacking(b,this->twoHopNeighborQueueLengths);
    doParsimPacking(b,this->threeHopNeighborAddresses);
    doParsimPacking(b,this->threeHopNeighborPositions);
    doParsimPacking(b,this->threeHopNeighborBetweennesses);
    doParsimPacking(b,this->threeHopNeighborQueueLengths);
}

void OptimizedGeographicGreedyRoutingBeacon::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->address);
    doParsimUnpacking(b,this->position);
    doParsimUnpacking(b,this->betweenness);
    doParsimUnpacking(b,this->queueLength);
    doParsimUnpacking(b,this->oneHopNeighborAddresses);
    doParsimUnpacking(b,this->oneHopNeighborPositions);
    doParsimUnpacking(b,this->oneHopNeighborBetweennesses);
    doParsimUnpacking(b,this->oneHopNeighborQueueLengths);
    doParsimUnpacking(b,this->twoHopNeighborAddresses);
    doParsimUnpacking(b,this->twoHopNeighborPositions);
    doParsimUnpacking(b,this->twoHopNeighborBetweennesses);
    doParsimUnpacking(b,this->twoHopNeighborQueueLengths);
    doParsimUnpacking(b,this->threeHopNeighborAddresses);
    doParsimUnpacking(b,this->threeHopNeighborPositions);
    doParsimUnpacking(b,this->threeHopNeighborBetweennesses);
    doParsimUnpacking(b,this->threeHopNeighborQueueLengths);
}

const L3Address& OptimizedGeographicGreedyRoutingBeacon::getAddress() const
{
    return this->address;
}

void OptimizedGeographicGreedyRoutingBeacon::setAddress(const L3Address& address)
{
    handleChange();
    this->address = address;
}

const Coord& OptimizedGeographicGreedyRoutingBeacon::getPosition() const
{
    return this->position;
}

void OptimizedGeographicGreedyRoutingBeacon::setPosition(const Coord& position)
{
    handleChange();
    this->position = position;
}

double OptimizedGeographicGreedyRoutingBeacon::getBetweenness() const
{
    return this->betweenness;
}

void OptimizedGeographicGreedyRoutingBeacon::setBetweenness(double betweenness)
{
    handleChange();
    this->betweenness = betweenness;
}

int OptimizedGeographicGreedyRoutingBeacon::getQueueLength() const
{
    return this->queueLength;
}

void OptimizedGeographicGreedyRoutingBeacon::setQueueLength(int queueLength)
{
    handleChange();
    this->queueLength = queueLength;
}

const L3AddressVector& OptimizedGeographicGreedyRoutingBeacon::getOneHopNeighborAddresses() const
{
    return this->oneHopNeighborAddresses;
}

void OptimizedGeographicGreedyRoutingBeacon::setOneHopNeighborAddresses(const L3AddressVector& oneHopNeighborAddresses)
{
    handleChange();
    this->oneHopNeighborAddresses = oneHopNeighborAddresses;
}

const CoordVector& OptimizedGeographicGreedyRoutingBeacon::getOneHopNeighborPositions() const
{
    return this->oneHopNeighborPositions;
}

void OptimizedGeographicGreedyRoutingBeacon::setOneHopNeighborPositions(const CoordVector& oneHopNeighborPositions)
{
    handleChange();
    this->oneHopNeighborPositions = oneHopNeighborPositions;
}

const DoubleVector& OptimizedGeographicGreedyRoutingBeacon::getOneHopNeighborBetweennesses() const
{
    return this->oneHopNeighborBetweennesses;
}

void OptimizedGeographicGreedyRoutingBeacon::setOneHopNeighborBetweennesses(const DoubleVector& oneHopNeighborBetweennesses)
{
    handleChange();
    this->oneHopNeighborBetweennesses = oneHopNeighborBetweennesses;
}

const IntegerVector& OptimizedGeographicGreedyRoutingBeacon::getOneHopNeighborQueueLengths() const
{
    return this->oneHopNeighborQueueLengths;
}

void OptimizedGeographicGreedyRoutingBeacon::setOneHopNeighborQueueLengths(const IntegerVector& oneHopNeighborQueueLengths)
{
    handleChange();
    this->oneHopNeighborQueueLengths = oneHopNeighborQueueLengths;
}

const L3AddressVector& OptimizedGeographicGreedyRoutingBeacon::getTwoHopNeighborAddresses() const
{
    return this->twoHopNeighborAddresses;
}

void OptimizedGeographicGreedyRoutingBeacon::setTwoHopNeighborAddresses(const L3AddressVector& twoHopNeighborAddresses)
{
    handleChange();
    this->twoHopNeighborAddresses = twoHopNeighborAddresses;
}

const CoordVector& OptimizedGeographicGreedyRoutingBeacon::getTwoHopNeighborPositions() const
{
    return this->twoHopNeighborPositions;
}

void OptimizedGeographicGreedyRoutingBeacon::setTwoHopNeighborPositions(const CoordVector& twoHopNeighborPositions)
{
    handleChange();
    this->twoHopNeighborPositions = twoHopNeighborPositions;
}

const DoubleVector& OptimizedGeographicGreedyRoutingBeacon::getTwoHopNeighborBetweennesses() const
{
    return this->twoHopNeighborBetweennesses;
}

void OptimizedGeographicGreedyRoutingBeacon::setTwoHopNeighborBetweennesses(const DoubleVector& twoHopNeighborBetweennesses)
{
    handleChange();
    this->twoHopNeighborBetweennesses = twoHopNeighborBetweennesses;
}

const IntegerVector& OptimizedGeographicGreedyRoutingBeacon::getTwoHopNeighborQueueLengths() const
{
    return this->twoHopNeighborQueueLengths;
}

void OptimizedGeographicGreedyRoutingBeacon::setTwoHopNeighborQueueLengths(const IntegerVector& twoHopNeighborQueueLengths)
{
    handleChange();
    this->twoHopNeighborQueueLengths = twoHopNeighborQueueLengths;
}

const L3AddressVector& OptimizedGeographicGreedyRoutingBeacon::getThreeHopNeighborAddresses() const
{
    return this->threeHopNeighborAddresses;
}

void OptimizedGeographicGreedyRoutingBeacon::setThreeHopNeighborAddresses(const L3AddressVector& threeHopNeighborAddresses)
{
    handleChange();
    this->threeHopNeighborAddresses = threeHopNeighborAddresses;
}

const CoordVector& OptimizedGeographicGreedyRoutingBeacon::getThreeHopNeighborPositions() const
{
    return this->threeHopNeighborPositions;
}

void OptimizedGeographicGreedyRoutingBeacon::setThreeHopNeighborPositions(const CoordVector& threeHopNeighborPositions)
{
    handleChange();
    this->threeHopNeighborPositions = threeHopNeighborPositions;
}

const DoubleVector& OptimizedGeographicGreedyRoutingBeacon::getThreeHopNeighborBetweennesses() const
{
    return this->threeHopNeighborBetweennesses;
}

void OptimizedGeographicGreedyRoutingBeacon::setThreeHopNeighborBetweennesses(const DoubleVector& threeHopNeighborBetweennesses)
{
    handleChange();
    this->threeHopNeighborBetweennesses = threeHopNeighborBetweennesses;
}

const IntegerVector& OptimizedGeographicGreedyRoutingBeacon::getThreeHopNeighborQueueLengths() const
{
    return this->threeHopNeighborQueueLengths;
}

void OptimizedGeographicGreedyRoutingBeacon::setThreeHopNeighborQueueLengths(const IntegerVector& threeHopNeighborQueueLengths)
{
    handleChange();
    this->threeHopNeighborQueueLengths = threeHopNeighborQueueLengths;
}

class OptimizedGeographicGreedyRoutingBeaconDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_address,
        FIELD_position,
        FIELD_betweenness,
        FIELD_queueLength,
        FIELD_oneHopNeighborAddresses,
        FIELD_oneHopNeighborPositions,
        FIELD_oneHopNeighborBetweennesses,
        FIELD_oneHopNeighborQueueLengths,
        FIELD_twoHopNeighborAddresses,
        FIELD_twoHopNeighborPositions,
        FIELD_twoHopNeighborBetweennesses,
        FIELD_twoHopNeighborQueueLengths,
        FIELD_threeHopNeighborAddresses,
        FIELD_threeHopNeighborPositions,
        FIELD_threeHopNeighborBetweennesses,
        FIELD_threeHopNeighborQueueLengths,
    };
  public:
    OptimizedGeographicGreedyRoutingBeaconDescriptor();
    virtual ~OptimizedGeographicGreedyRoutingBeaconDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(OptimizedGeographicGreedyRoutingBeaconDescriptor)

OptimizedGeographicGreedyRoutingBeaconDescriptor::OptimizedGeographicGreedyRoutingBeaconDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::OptimizedGeographicGreedyRoutingBeacon)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

OptimizedGeographicGreedyRoutingBeaconDescriptor::~OptimizedGeographicGreedyRoutingBeaconDescriptor()
{
    delete[] propertynames;
}

bool OptimizedGeographicGreedyRoutingBeaconDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<OptimizedGeographicGreedyRoutingBeacon *>(obj)!=nullptr;
}

const char **OptimizedGeographicGreedyRoutingBeaconDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *OptimizedGeographicGreedyRoutingBeaconDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 16+basedesc->getFieldCount() : 16;
}

unsigned int OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        0,    // FIELD_address
        FD_ISCOMPOUND,    // FIELD_position
        FD_ISEDITABLE,    // FIELD_betweenness
        FD_ISEDITABLE,    // FIELD_queueLength
        FD_ISCOMPOUND,    // FIELD_oneHopNeighborAddresses
        FD_ISCOMPOUND,    // FIELD_oneHopNeighborPositions
        FD_ISCOMPOUND,    // FIELD_oneHopNeighborBetweennesses
        FD_ISCOMPOUND,    // FIELD_oneHopNeighborQueueLengths
        FD_ISCOMPOUND,    // FIELD_twoHopNeighborAddresses
        FD_ISCOMPOUND,    // FIELD_twoHopNeighborPositions
        FD_ISCOMPOUND,    // FIELD_twoHopNeighborBetweennesses
        FD_ISCOMPOUND,    // FIELD_twoHopNeighborQueueLengths
        FD_ISCOMPOUND,    // FIELD_threeHopNeighborAddresses
        FD_ISCOMPOUND,    // FIELD_threeHopNeighborPositions
        FD_ISCOMPOUND,    // FIELD_threeHopNeighborBetweennesses
        FD_ISCOMPOUND,    // FIELD_threeHopNeighborQueueLengths
    };
    return (field >= 0 && field < 16) ? fieldTypeFlags[field] : 0;
}

const char *OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "address",
        "position",
        "betweenness",
        "queueLength",
        "oneHopNeighborAddresses",
        "oneHopNeighborPositions",
        "oneHopNeighborBetweennesses",
        "oneHopNeighborQueueLengths",
        "twoHopNeighborAddresses",
        "twoHopNeighborPositions",
        "twoHopNeighborBetweennesses",
        "twoHopNeighborQueueLengths",
        "threeHopNeighborAddresses",
        "threeHopNeighborPositions",
        "threeHopNeighborBetweennesses",
        "threeHopNeighborQueueLengths",
    };
    return (field >= 0 && field < 16) ? fieldNames[field] : nullptr;
}

int OptimizedGeographicGreedyRoutingBeaconDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'a' && strcmp(fieldName, "address") == 0) return base+0;
    if (fieldName[0] == 'p' && strcmp(fieldName, "position") == 0) return base+1;
    if (fieldName[0] == 'b' && strcmp(fieldName, "betweenness") == 0) return base+2;
    if (fieldName[0] == 'q' && strcmp(fieldName, "queueLength") == 0) return base+3;
    if (fieldName[0] == 'o' && strcmp(fieldName, "oneHopNeighborAddresses") == 0) return base+4;
    if (fieldName[0] == 'o' && strcmp(fieldName, "oneHopNeighborPositions") == 0) return base+5;
    if (fieldName[0] == 'o' && strcmp(fieldName, "oneHopNeighborBetweennesses") == 0) return base+6;
    if (fieldName[0] == 'o' && strcmp(fieldName, "oneHopNeighborQueueLengths") == 0) return base+7;
    if (fieldName[0] == 't' && strcmp(fieldName, "twoHopNeighborAddresses") == 0) return base+8;
    if (fieldName[0] == 't' && strcmp(fieldName, "twoHopNeighborPositions") == 0) return base+9;
    if (fieldName[0] == 't' && strcmp(fieldName, "twoHopNeighborBetweennesses") == 0) return base+10;
    if (fieldName[0] == 't' && strcmp(fieldName, "twoHopNeighborQueueLengths") == 0) return base+11;
    if (fieldName[0] == 't' && strcmp(fieldName, "threeHopNeighborAddresses") == 0) return base+12;
    if (fieldName[0] == 't' && strcmp(fieldName, "threeHopNeighborPositions") == 0) return base+13;
    if (fieldName[0] == 't' && strcmp(fieldName, "threeHopNeighborBetweennesses") == 0) return base+14;
    if (fieldName[0] == 't' && strcmp(fieldName, "threeHopNeighborQueueLengths") == 0) return base+15;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "inet::L3Address",    // FIELD_address
        "inet::Coord",    // FIELD_position
        "double",    // FIELD_betweenness
        "int",    // FIELD_queueLength
        "inet::L3AddressVector",    // FIELD_oneHopNeighborAddresses
        "inet::CoordVector",    // FIELD_oneHopNeighborPositions
        "inet::DoubleVector",    // FIELD_oneHopNeighborBetweennesses
        "inet::IntegerVector",    // FIELD_oneHopNeighborQueueLengths
        "inet::L3AddressVector",    // FIELD_twoHopNeighborAddresses
        "inet::CoordVector",    // FIELD_twoHopNeighborPositions
        "inet::DoubleVector",    // FIELD_twoHopNeighborBetweennesses
        "inet::IntegerVector",    // FIELD_twoHopNeighborQueueLengths
        "inet::L3AddressVector",    // FIELD_threeHopNeighborAddresses
        "inet::CoordVector",    // FIELD_threeHopNeighborPositions
        "inet::DoubleVector",    // FIELD_threeHopNeighborBetweennesses
        "inet::IntegerVector",    // FIELD_threeHopNeighborQueueLengths
    };
    return (field >= 0 && field < 16) ? fieldTypeStrings[field] : nullptr;
}

const char **OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingBeacon *pp = (OptimizedGeographicGreedyRoutingBeacon *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingBeacon *pp = (OptimizedGeographicGreedyRoutingBeacon *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingBeacon *pp = (OptimizedGeographicGreedyRoutingBeacon *)object; (void)pp;
    switch (field) {
        case FIELD_address: return pp->getAddress().str();
        case FIELD_position: {std::stringstream out; out << pp->getPosition(); return out.str();}
        case FIELD_betweenness: return double2string(pp->getBetweenness());
        case FIELD_queueLength: return long2string(pp->getQueueLength());
        case FIELD_oneHopNeighborAddresses: {std::stringstream out; out << pp->getOneHopNeighborAddresses(); return out.str();}
        case FIELD_oneHopNeighborPositions: {std::stringstream out; out << pp->getOneHopNeighborPositions(); return out.str();}
        case FIELD_oneHopNeighborBetweennesses: {std::stringstream out; out << pp->getOneHopNeighborBetweennesses(); return out.str();}
        case FIELD_oneHopNeighborQueueLengths: {std::stringstream out; out << pp->getOneHopNeighborQueueLengths(); return out.str();}
        case FIELD_twoHopNeighborAddresses: {std::stringstream out; out << pp->getTwoHopNeighborAddresses(); return out.str();}
        case FIELD_twoHopNeighborPositions: {std::stringstream out; out << pp->getTwoHopNeighborPositions(); return out.str();}
        case FIELD_twoHopNeighborBetweennesses: {std::stringstream out; out << pp->getTwoHopNeighborBetweennesses(); return out.str();}
        case FIELD_twoHopNeighborQueueLengths: {std::stringstream out; out << pp->getTwoHopNeighborQueueLengths(); return out.str();}
        case FIELD_threeHopNeighborAddresses: {std::stringstream out; out << pp->getThreeHopNeighborAddresses(); return out.str();}
        case FIELD_threeHopNeighborPositions: {std::stringstream out; out << pp->getThreeHopNeighborPositions(); return out.str();}
        case FIELD_threeHopNeighborBetweennesses: {std::stringstream out; out << pp->getThreeHopNeighborBetweennesses(); return out.str();}
        case FIELD_threeHopNeighborQueueLengths: {std::stringstream out; out << pp->getThreeHopNeighborQueueLengths(); return out.str();}
        default: return "";
    }
}

bool OptimizedGeographicGreedyRoutingBeaconDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingBeacon *pp = (OptimizedGeographicGreedyRoutingBeacon *)object; (void)pp;
    switch (field) {
        case FIELD_betweenness: pp->setBetweenness(string2double(value)); return true;
        case FIELD_queueLength: pp->setQueueLength(string2long(value)); return true;
        default: return false;
    }
}

const char *OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_position: return omnetpp::opp_typename(typeid(Coord));
        case FIELD_oneHopNeighborAddresses: return omnetpp::opp_typename(typeid(L3AddressVector));
        case FIELD_oneHopNeighborPositions: return omnetpp::opp_typename(typeid(CoordVector));
        case FIELD_oneHopNeighborBetweennesses: return omnetpp::opp_typename(typeid(DoubleVector));
        case FIELD_oneHopNeighborQueueLengths: return omnetpp::opp_typename(typeid(IntegerVector));
        case FIELD_twoHopNeighborAddresses: return omnetpp::opp_typename(typeid(L3AddressVector));
        case FIELD_twoHopNeighborPositions: return omnetpp::opp_typename(typeid(CoordVector));
        case FIELD_twoHopNeighborBetweennesses: return omnetpp::opp_typename(typeid(DoubleVector));
        case FIELD_twoHopNeighborQueueLengths: return omnetpp::opp_typename(typeid(IntegerVector));
        case FIELD_threeHopNeighborAddresses: return omnetpp::opp_typename(typeid(L3AddressVector));
        case FIELD_threeHopNeighborPositions: return omnetpp::opp_typename(typeid(CoordVector));
        case FIELD_threeHopNeighborBetweennesses: return omnetpp::opp_typename(typeid(DoubleVector));
        case FIELD_threeHopNeighborQueueLengths: return omnetpp::opp_typename(typeid(IntegerVector));
        default: return nullptr;
    };
}

void *OptimizedGeographicGreedyRoutingBeaconDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingBeacon *pp = (OptimizedGeographicGreedyRoutingBeacon *)object; (void)pp;
    switch (field) {
        case FIELD_address: return toVoidPtr(&pp->getAddress()); break;
        case FIELD_position: return toVoidPtr(&pp->getPosition()); break;
        case FIELD_oneHopNeighborAddresses: return toVoidPtr(&pp->getOneHopNeighborAddresses()); break;
        case FIELD_oneHopNeighborPositions: return toVoidPtr(&pp->getOneHopNeighborPositions()); break;
        case FIELD_oneHopNeighborBetweennesses: return toVoidPtr(&pp->getOneHopNeighborBetweennesses()); break;
        case FIELD_oneHopNeighborQueueLengths: return toVoidPtr(&pp->getOneHopNeighborQueueLengths()); break;
        case FIELD_twoHopNeighborAddresses: return toVoidPtr(&pp->getTwoHopNeighborAddresses()); break;
        case FIELD_twoHopNeighborPositions: return toVoidPtr(&pp->getTwoHopNeighborPositions()); break;
        case FIELD_twoHopNeighborBetweennesses: return toVoidPtr(&pp->getTwoHopNeighborBetweennesses()); break;
        case FIELD_twoHopNeighborQueueLengths: return toVoidPtr(&pp->getTwoHopNeighborQueueLengths()); break;
        case FIELD_threeHopNeighborAddresses: return toVoidPtr(&pp->getThreeHopNeighborAddresses()); break;
        case FIELD_threeHopNeighborPositions: return toVoidPtr(&pp->getThreeHopNeighborPositions()); break;
        case FIELD_threeHopNeighborBetweennesses: return toVoidPtr(&pp->getThreeHopNeighborBetweennesses()); break;
        case FIELD_threeHopNeighborQueueLengths: return toVoidPtr(&pp->getThreeHopNeighborQueueLengths()); break;
        default: return nullptr;
    }
}

Register_Class(OptimizedGeographicGreedyRoutingOption)

OptimizedGeographicGreedyRoutingOption::OptimizedGeographicGreedyRoutingOption() : ::inet::TlvOptionBase()
{
}

OptimizedGeographicGreedyRoutingOption::OptimizedGeographicGreedyRoutingOption(const OptimizedGeographicGreedyRoutingOption& other) : ::inet::TlvOptionBase(other)
{
    copy(other);
}

OptimizedGeographicGreedyRoutingOption::~OptimizedGeographicGreedyRoutingOption()
{
}

OptimizedGeographicGreedyRoutingOption& OptimizedGeographicGreedyRoutingOption::operator=(const OptimizedGeographicGreedyRoutingOption& other)
{
    if (this == &other) return *this;
    ::inet::TlvOptionBase::operator=(other);
    copy(other);
    return *this;
}

void OptimizedGeographicGreedyRoutingOption::copy(const OptimizedGeographicGreedyRoutingOption& other)
{
    this->routingMode = other.routingMode;
    this->destinationPosition = other.destinationPosition;
    this->senderAddress = other.senderAddress;
    this->backupStartPosition = other.backupStartPosition;
    this->backupStartAddress = other.backupStartAddress;
    this->backupStartExpectedAdvance = other.backupStartExpectedAdvance;
}

void OptimizedGeographicGreedyRoutingOption::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::TlvOptionBase::parsimPack(b);
    doParsimPacking(b,this->routingMode);
    doParsimPacking(b,this->destinationPosition);
    doParsimPacking(b,this->senderAddress);
    doParsimPacking(b,this->backupStartPosition);
    doParsimPacking(b,this->backupStartAddress);
    doParsimPacking(b,this->backupStartExpectedAdvance);
}

void OptimizedGeographicGreedyRoutingOption::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::TlvOptionBase::parsimUnpack(b);
    doParsimUnpacking(b,this->routingMode);
    doParsimUnpacking(b,this->destinationPosition);
    doParsimUnpacking(b,this->senderAddress);
    doParsimUnpacking(b,this->backupStartPosition);
    doParsimUnpacking(b,this->backupStartAddress);
    doParsimUnpacking(b,this->backupStartExpectedAdvance);
}

inet::GpsrForwardingMode OptimizedGeographicGreedyRoutingOption::getRoutingMode() const
{
    return this->routingMode;
}

void OptimizedGeographicGreedyRoutingOption::setRoutingMode(inet::GpsrForwardingMode routingMode)
{
    this->routingMode = routingMode;
}

const Coord& OptimizedGeographicGreedyRoutingOption::getDestinationPosition() const
{
    return this->destinationPosition;
}

void OptimizedGeographicGreedyRoutingOption::setDestinationPosition(const Coord& destinationPosition)
{
    this->destinationPosition = destinationPosition;
}

const L3Address& OptimizedGeographicGreedyRoutingOption::getSenderAddress() const
{
    return this->senderAddress;
}

void OptimizedGeographicGreedyRoutingOption::setSenderAddress(const L3Address& senderAddress)
{
    this->senderAddress = senderAddress;
}

const Coord& OptimizedGeographicGreedyRoutingOption::getBackupStartPosition() const
{
    return this->backupStartPosition;
}

void OptimizedGeographicGreedyRoutingOption::setBackupStartPosition(const Coord& backupStartPosition)
{
    this->backupStartPosition = backupStartPosition;
}

const L3Address& OptimizedGeographicGreedyRoutingOption::getBackupStartAddress() const
{
    return this->backupStartAddress;
}

void OptimizedGeographicGreedyRoutingOption::setBackupStartAddress(const L3Address& backupStartAddress)
{
    this->backupStartAddress = backupStartAddress;
}

double OptimizedGeographicGreedyRoutingOption::getBackupStartExpectedAdvance() const
{
    return this->backupStartExpectedAdvance;
}

void OptimizedGeographicGreedyRoutingOption::setBackupStartExpectedAdvance(double backupStartExpectedAdvance)
{
    this->backupStartExpectedAdvance = backupStartExpectedAdvance;
}

class OptimizedGeographicGreedyRoutingOptionDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_routingMode,
        FIELD_destinationPosition,
        FIELD_senderAddress,
        FIELD_backupStartPosition,
        FIELD_backupStartAddress,
        FIELD_backupStartExpectedAdvance,
    };
  public:
    OptimizedGeographicGreedyRoutingOptionDescriptor();
    virtual ~OptimizedGeographicGreedyRoutingOptionDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(OptimizedGeographicGreedyRoutingOptionDescriptor)

OptimizedGeographicGreedyRoutingOptionDescriptor::OptimizedGeographicGreedyRoutingOptionDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::OptimizedGeographicGreedyRoutingOption)), "inet::TlvOptionBase")
{
    propertynames = nullptr;
}

OptimizedGeographicGreedyRoutingOptionDescriptor::~OptimizedGeographicGreedyRoutingOptionDescriptor()
{
    delete[] propertynames;
}

bool OptimizedGeographicGreedyRoutingOptionDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<OptimizedGeographicGreedyRoutingOption *>(obj)!=nullptr;
}

const char **OptimizedGeographicGreedyRoutingOptionDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *OptimizedGeographicGreedyRoutingOptionDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 6+basedesc->getFieldCount() : 6;
}

unsigned int OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_routingMode
        FD_ISCOMPOUND,    // FIELD_destinationPosition
        0,    // FIELD_senderAddress
        FD_ISCOMPOUND,    // FIELD_backupStartPosition
        0,    // FIELD_backupStartAddress
        FD_ISEDITABLE,    // FIELD_backupStartExpectedAdvance
    };
    return (field >= 0 && field < 6) ? fieldTypeFlags[field] : 0;
}

const char *OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "routingMode",
        "destinationPosition",
        "senderAddress",
        "backupStartPosition",
        "backupStartAddress",
        "backupStartExpectedAdvance",
    };
    return (field >= 0 && field < 6) ? fieldNames[field] : nullptr;
}

int OptimizedGeographicGreedyRoutingOptionDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'r' && strcmp(fieldName, "routingMode") == 0) return base+0;
    if (fieldName[0] == 'd' && strcmp(fieldName, "destinationPosition") == 0) return base+1;
    if (fieldName[0] == 's' && strcmp(fieldName, "senderAddress") == 0) return base+2;
    if (fieldName[0] == 'b' && strcmp(fieldName, "backupStartPosition") == 0) return base+3;
    if (fieldName[0] == 'b' && strcmp(fieldName, "backupStartAddress") == 0) return base+4;
    if (fieldName[0] == 'b' && strcmp(fieldName, "backupStartExpectedAdvance") == 0) return base+5;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "inet::GpsrForwardingMode",    // FIELD_routingMode
        "inet::Coord",    // FIELD_destinationPosition
        "inet::L3Address",    // FIELD_senderAddress
        "inet::Coord",    // FIELD_backupStartPosition
        "inet::L3Address",    // FIELD_backupStartAddress
        "double",    // FIELD_backupStartExpectedAdvance
    };
    return (field >= 0 && field < 6) ? fieldTypeStrings[field] : nullptr;
}

const char **OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_routingMode: {
            static const char *names[] = { "enum",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_routingMode:
            if (!strcmp(propertyname, "enum")) return "inet::GpsrForwardingMode";
            return nullptr;
        default: return nullptr;
    }
}

int OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingOption *pp = (OptimizedGeographicGreedyRoutingOption *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingOption *pp = (OptimizedGeographicGreedyRoutingOption *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingOption *pp = (OptimizedGeographicGreedyRoutingOption *)object; (void)pp;
    switch (field) {
        case FIELD_routingMode: return enum2string(pp->getRoutingMode(), "inet::GpsrForwardingMode");
        case FIELD_destinationPosition: {std::stringstream out; out << pp->getDestinationPosition(); return out.str();}
        case FIELD_senderAddress: return pp->getSenderAddress().str();
        case FIELD_backupStartPosition: {std::stringstream out; out << pp->getBackupStartPosition(); return out.str();}
        case FIELD_backupStartAddress: return pp->getBackupStartAddress().str();
        case FIELD_backupStartExpectedAdvance: return double2string(pp->getBackupStartExpectedAdvance());
        default: return "";
    }
}

bool OptimizedGeographicGreedyRoutingOptionDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingOption *pp = (OptimizedGeographicGreedyRoutingOption *)object; (void)pp;
    switch (field) {
        case FIELD_routingMode: pp->setRoutingMode((inet::GpsrForwardingMode)string2enum(value, "inet::GpsrForwardingMode")); return true;
        case FIELD_backupStartExpectedAdvance: pp->setBackupStartExpectedAdvance(string2double(value)); return true;
        default: return false;
    }
}

const char *OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_destinationPosition: return omnetpp::opp_typename(typeid(Coord));
        case FIELD_backupStartPosition: return omnetpp::opp_typename(typeid(Coord));
        default: return nullptr;
    };
}

void *OptimizedGeographicGreedyRoutingOptionDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    OptimizedGeographicGreedyRoutingOption *pp = (OptimizedGeographicGreedyRoutingOption *)object; (void)pp;
    switch (field) {
        case FIELD_destinationPosition: return toVoidPtr(&pp->getDestinationPosition()); break;
        case FIELD_senderAddress: return toVoidPtr(&pp->getSenderAddress()); break;
        case FIELD_backupStartPosition: return toVoidPtr(&pp->getBackupStartPosition()); break;
        case FIELD_backupStartAddress: return toVoidPtr(&pp->getBackupStartAddress()); break;
        default: return nullptr;
    }
}

} // namespace inet

