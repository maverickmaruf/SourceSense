import { useState } from 'react';
import { KeyRound } from 'lucide-react';
import { getAdminKey, setAdminKey } from '../utils/api';

/** Small "Admin key" toggle for pages that write data. The key stays in this browser only. */
export default function AdminKeyControl({ onSaved }) {
  const [open, setOpen] = useState(false);
  const [value, setValue] = useState(getAdminKey());
  return (
    <div className="text-[10.5px]">
      <button className="text-slate-500 hover:text-slate-800 inline-flex items-center gap-1" onClick={() => setOpen(v => !v)}>
        <KeyRound size={11} /> Admin key {getAdminKey() ? '(set)' : '(not set — fine on localhost)'}
      </button>
      {open && (
        <div className="flex gap-2 mt-1">
          <input type="password" className="tech-input text-xs flex-1" value={value} onChange={e => setValue(e.target.value)}
            placeholder="ADMIN_API_KEY from the server" />
          <button className="tech-btn text-xs" onClick={() => { setAdminKey(value); setOpen(false); onSaved?.(); }}>Save</button>
        </div>
      )}
    </div>
  );
}
