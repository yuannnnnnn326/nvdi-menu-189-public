"""Reviewed import delta for the private 1.89 menu build."""
def verify_delta(delta):
    if delta.get('baseline_sha256') != '73caafd0f77faf34b6c2d5ef2439cc0b07966a01dc15b57385aba605b732e14d':
        raise ValueError('Unexpected build148 import baseline SHA-256')
    if delta.get('baseline_import_count') != 91:
        raise ValueError('Unexpected build148 import baseline count')
    audit = delta.get('sdk_audit') or {}
    count = delta.get('candidate_import_count')
    if not audit.get('all_valid') or audit.get('matched') != count or audit.get('failed'):
        raise ValueError('Candidate imports are not all resolved by the selected iOS SDK')
    for key in ('added_imports','removed_imports','changed_bindings','added_dependencies','removed_dependencies'):
        if not isinstance(delta.get(key), list):
            raise ValueError('Malformed import delta: '+key)

    if (count != 90 or delta['removed_imports'] != ['_objc_enumerationMutation']
            or any(delta[k] for k in ('added_imports','changed_bindings','added_dependencies','removed_dependencies'))):
        raise ValueError('Import delta differs from verified 154')
